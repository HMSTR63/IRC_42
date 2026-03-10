# ft_IRC Server - Detailed Explanation

## 1. Startup & Initialization

The entry point is `main.cpp`. It validates two arguments: `<port>` and `<password>`, then constructs a `Server` object and calls `server.run()`.

The **Server constructor** (`src/Server.cpp`) does all socket setup in order:

| Step | System Call | Purpose |
|------|-----------|---------|
| 1 | `socket(AF_INET, SOCK_STREAM, 0)` | Create a TCP socket |
| 2 | `setsockopt(SO_REUSEADDR)` | Allow immediate port reuse after restart |
| 3 | `fcntl(F_SETFL, O_NONBLOCK)` | Make server socket **non-blocking** |
| 4 | `bind(addr, port)` | Bind to `0.0.0.0:<port>` |
| 5 | `listen(SOMAXCONN)` | Start listening for connections |
| 6 | Add server fd to `_pollfds` | So `poll()` monitors it for new connections |

---

## 2. The Event Loop (`poll()`) - Heart of the Server

`Server::run()` is the main loop. It uses **`poll()`** for I/O multiplexing — this is how a single-threaded server handles many clients simultaneously without blocking.

**How `poll()` works:**
- The server maintains a vector `_pollfds` containing ALL file descriptors (server socket + every connected client)
- `poll()` **blocks** until at least one fd has data ready to read (`POLLIN` event)
- When it returns, the server iterates over all fds checking which ones have activity

**Two types of events:**
1. **Server fd has POLLIN** → A new client is trying to connect → call `acceptNewClient()`
2. **Client fd has POLLIN** → A connected client sent data → call `handleClientMessage(fd)`

After processing all events, `cleanupClients()` removes any clients that were marked for removal during the iteration (deferred deletion to avoid invalidating iterators).

> See diagram: `docs/diagrams/05_poll_event_loop.md`

---

## 3. Class Architecture

Three classes form the data model:

> See diagram: `docs/diagrams/04_class_diagram.md`

### `Server` - The Orchestrator
Owns everything: the socket, the poll array, all clients, and all channels.

**Key data structures:**
- `_pollfds` (`vector<pollfd>`) — all fds being monitored by `poll()`
- `_clients` (`map<int, Client>`) — maps file descriptor → Client object
- `_channels` (`map<string, Channel*>`) — maps channel name → heap-allocated Channel
- `_clientsToRemove` (`vector<int>`) — deferred removal queue

### `Client` - One Connected User
Each TCP connection becomes a Client. Stores identity and state:

| Field | Purpose |
|-------|---------|
| `_fd` | Socket file descriptor |
| `_nickname` | IRC nick (e.g. "alice") |
| `_username` | Username from USER command |
| `_hostname` | IP address from `accept()` |
| `_buffer` | Accumulates partial TCP data until `\r\n` |
| `_isRegistered` | True after PASS + NICK + USER complete |
| `_hasGivenPassword` | True after correct PASS |
| `_joinedChannels` | List of channel names this client is in |

The `reply()` method sends a message back to this client via `send()`.

### `Channel` - A Chat Room
Created dynamically when the first user JOINs. The creator becomes the first **operator**.

| Field | Purpose |
|-------|---------|
| `_members` (`map<int, Client*>`) | All users in the channel |
| `_operators` (`set<Client*>`) | Users with operator (@) privilege |
| `_invited` (`set<Client*>`) | Users invited to join (for +i mode) |
| `_inviteOnly` | +i mode flag |
| `_topicRestricted` | +t mode flag (default: true) |
| `_keyRequired` | +k mode flag |
| `_userLimit` | +l mode value |

`broadcast()` sends to ALL members. `broadcastExcept()` sends to all EXCEPT the sender (used for PRIVMSG).

---

## 4. Client Registration Flow

Before executing any commands other than `PASS`, `NICK`, `USER`, and `QUIT`, a client must be **registered**. Registration requires all three steps:

1. **`PASS <password>`** — Must match the server password. Sets `_hasGivenPassword = true`
2. **`NICK <nickname>`** — Validates per RFC 2812 (max 9 chars, starts with letter/special, no duplicates)
3. **`USER <username> 0 * :<realname>`** — Sets username and realname

Once all three are provided and the password was correct, the server sends the **welcome burst**:
```
:ft_irc.42 001 alice :Welcome to the FT_IRC Network, alice!alice@127.0.0.1
:ft_irc.42 002 alice :Your host is ft_irc.42, running version 1.0
:ft_irc.42 003 alice :This server was created <date>
:ft_irc.42 004 alice ft_irc.42 1.0 - itkol
```

> See diagram: `docs/diagrams/02_client_lifecycle.md`

---

## 5. Message Parsing

`handleClientMessage()` handles raw TCP data:

1. **`recv()`** reads up to 1024 bytes from the client socket
2. Data is **appended to a per-client buffer** (TCP doesn't guarantee message boundaries!)
3. The buffer is scanned for `\r\n` or `\n` delimiters
4. Each complete line is extracted and passed to `parseCommand()`

`parseCommand()` splits the line into:
- **Command** — first word (e.g. `JOIN`, `PRIVMSG`)
- **Arguments** — remaining words. A `:` prefix means "everything after this is one argument" (trailing parameter)

Example: `PRIVMSG #general :Hello world!` → cmd=`PRIVMSG`, args=[`#general`, `Hello world!`]

---

## 6. Command Handlers

All handlers follow the pattern: `void xCommand(Server &server, Client *client, vector<string> &args)`

> See diagram: `docs/diagrams/03_command_routing.md`

### Channel Commands

| Command | What it does |
|---------|-------------|
| **JOIN #chan [key]** | Creates channel if new (creator = operator), or joins existing. Checks: invite-only, key, user limit. Sends JOIN message + topic + NAMES list. `JOIN 0` leaves all channels. |
| **PART #chan [:reason]** | Leaves channel. Broadcasts PART message. Deletes channel if empty. |
| **KICK #chan user [:reason]** | Operators only. Removes target from channel. Special logic for ModBot (can't kick operators). |
| **INVITE user #chan** | Adds user to invite list. If channel is +i, only operators can invite. |
| **TOPIC #chan [:topic]** | Without topic arg: shows current topic. With topic: sets it (operators only if +t). |
| **MODE #chan [+/-flags] [params]** | Query or change channel modes. See modes table below. |

### Messaging Commands

| Command | What it does |
|---------|-------------|
| **PRIVMSG target :msg** | Send to channel (broadcasts to all except sender) or to a user (direct). |
| **NOTICE target :msg** | Same as PRIVMSG but **never generates error replies** (RFC requirement to prevent bot loops). |

### Connection Commands

| Command | What it does |
|---------|-------------|
| **PING token** | Server replies with `PONG :token` (keepalive) |
| **QUIT [:reason]** | Leaves all channels, broadcasts QUIT to each, sends ERROR, marks for removal |

### Channel Modes (MODE)

> See diagram: `docs/diagrams/06_channel_modes_and_permissions.md`

| Flag | Name | Parameter | Effect |
|------|------|-----------|--------|
| `+i` | Invite Only | none | Only invited users can JOIN |
| `+t` | Topic Restricted | none | Only operators can change topic (default ON) |
| `+k` | Key | password | Requires password to JOIN |
| `+l` | Limit | number | Max members in channel |
| `+o` | Operator | nickname | Grant/revoke operator status |

---

## 7. Deferred Client Removal

The server cannot remove a client in the middle of iterating `_pollfds`. Instead:

1. `markClientForRemove(fd)` adds the fd to `_clientsToRemove`
2. After all events in the current `poll()` cycle are processed, `cleanupClients()` calls `removeClient(fd)` for each
3. `removeClient()` erases from `_pollfds`, erases from `_clients`, and calls `close(fd)`

---

## 8. Bonus: ModBot (Moderation Bot)

The bot (`Bot/Bot_bonus.cpp`) is a **separate process** that connects to the server as a regular IRC client with nick "ModBot".

> See diagram: `docs/diagrams/07_modbot_flow.md`

**What it does:**
- **Bad word detection** — If a message contains a banned word, kicks the sender with "Language policy violation"
- **Spam detection** — If a user sends the same message 3+ times in a row, kicks them with "Spamming detected"
- **`!kick <nick>`** — Any user can request the bot to kick someone (bot sends `KICK` on their behalf, but validates the requester is an operator)
- **`!help`** — Shows available commands

---

## 9. File Structure Summary

```
main.cpp                    → Entry point, argument validation
src/Server.cpp              → Socket setup, poll loop, command routing, registration
src/Client.cpp              → Client state, buffer management, reply()
src/Channel.cpp             → Member/operator/invite management, broadcasting
src/commands/Join.cpp       → JOIN handler (create/join channels)
src/commands/Part.cpp       → PART handler (leave channels)
src/commands/Kick.cpp       → KICK handler (remove users, ModBot logic)
src/commands/Invite.cpp     → INVITE handler (invite-only support)
src/commands/Topic.cpp      → TOPIC handler (get/set channel topic)
src/commands/Mode.cpp       → MODE handler (i/t/k/l/o modes)
src/commands/Privmsg.cpp    → PRIVMSG handler (channel & user messaging)
src/commands/Notice.cpp     → NOTICE handler (silent messaging)
src/commands/Quit.cpp       → QUIT handler (clean disconnect)
Bot/Bot_bonus.cpp           → Moderation bot (bonus)
include/Replies.hpp         → All IRC numeric reply macros (001, 332, 461, etc.)
```

---

## Diagrams Index

All architecture diagrams are in `docs/diagrams/`:

| File | Description |
|------|-------------|
| `01_high_level_architecture.md` | Overall server architecture overview |
| `02_client_lifecycle.md` | Registration → messaging → disconnect sequence |
| `03_command_routing.md` | How commands are dispatched |
| `04_class_diagram.md` | Server, Client, Channel class relationships |
| `05_poll_event_loop.md` | The poll() loop internals |
| `06_channel_modes_and_permissions.md` | Mode flags and permission model |
| `07_modbot_flow.md` | Bot moderation sequence |
