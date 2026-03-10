# Command Routing

```mermaid
flowchart LR
    subgraph "executeCommand()"
        CMD["Incoming Command"]
        CMD --> REG{Registered?}
        REG -->|No| P1["PASS / NICK / USER / QUIT only"]
        REG -->|Yes| ROUTE["Route to handler"]
        
        ROUTE --> JOIN["JOIN"]
        ROUTE --> PART["PART"]
        ROUTE --> KICK["KICK"]
        ROUTE --> INVITE["INVITE"]
        ROUTE --> TOPIC["TOPIC"]
        ROUTE --> MODE["MODE"]
        ROUTE --> PRIVMSG["PRIVMSG"]
        ROUTE --> NOTICE["NOTICE"]
        ROUTE --> QUIT["QUIT"]
        ROUTE --> PING["PING/PONG"]
    end

    style CMD fill:#FF5722,color:white
    style REG fill:#FFC107,color:black
    style ROUTE fill:#2196F3,color:white
    style JOIN fill:#4CAF50,color:white
    style PART fill:#4CAF50,color:white
    style KICK fill:#F44336,color:white
    style INVITE fill:#9C27B0,color:white
    style TOPIC fill:#00BCD4,color:white
    style MODE fill:#FF9800,color:white
    style PRIVMSG fill:#3F51B5,color:white
    style NOTICE fill:#3F51B5,color:white
    style QUIT fill:#F44336,color:white
    style PING fill:#607D8B,color:white
```
