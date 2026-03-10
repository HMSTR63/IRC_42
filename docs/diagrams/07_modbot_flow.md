# Bonus: ModBot Moderation Flow

```mermaid
sequenceDiagram
    participant B as Bot - ModBot
    participant S as IRC Server
    participant U as User - alice

    B->>S: PASS password
    B->>S: NICK ModBot
    B->>S: USER modbot 0 * :Moderation Bot
    S->>B: 001 Welcome
    B->>S: JOIN #general
    
    Note over B,U: Bot monitors all messages

    U->>S: PRIVMSG #general :hello
    S->>B: :alice!... PRIVMSG #general :hello
    Note over B: message OK, no action

    U->>S: PRIVMSG #general :badword
    S->>B: :alice!... PRIVMSG #general :badword
    B->>S: KICK #general alice :Language policy violation

    U->>S: PRIVMSG #general :same msg x3
    S->>B: repeated message detected
    B->>S: KICK #general alice :Spamming detected

    U->>S: PRIVMSG #general :!kick bob
    S->>B: :alice!... PRIVMSG #general :!kick bob
    B->>S: KICK #general bob :Kicked by ModBot on behalf of alice
```
