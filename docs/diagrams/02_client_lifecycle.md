# Client Lifecycle - Registration to Disconnect

```mermaid
sequenceDiagram
    participant C as IRC Client
    participant S as Server (poll loop)
    participant Cl as Client Object
    
    Note over S: Server socket listening on port

    C->>S: TCP Connect
    S->>S: accept() → new_client_fd
    S->>Cl: Create Client(fd), add to _clients
    S->>S: Add fd to _pollfds

    C->>S: PASS mypassword\r\n
    S->>Cl: setHasGivenPassword(true)

    C->>S: NICK alice\r\n
    S->>Cl: setNickname("alice")

    C->>S: USER alice 0 * :Alice Smith\r\n
    S->>Cl: setUsername("alice"), setRealname("Alice Smith")
    S->>Cl: setIsRegistered(true)
    Cl->>C: :ft_irc.42 001 alice :Welcome to the FT_IRC Network

    Note over C,S: Client is now fully registered!
    
    C->>S: JOIN #general\r\n
    S->>S: Create Channel "#general", alice = operator
    S->>C: JOIN + TOPIC + NAMES replies

    C->>S: PRIVMSG #general :Hello everyone!\r\n
    S->>S: broadcast to all members except sender

    C->>S: QUIT :Goodbye\r\n
    S->>S: Remove from all channels, close fd
    S->>C: ERROR :Closing Link
```
