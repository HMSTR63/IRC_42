# The poll() Event Loop - Heart of the Server

```mermaid
flowchart TB
    subgraph "poll() Event Loop - Server::run()"
        START["while (_running)"] --> POLL["poll(_pollfds, size, -1)"]
        POLL --> ITERATE["for each pollfd with POLLIN"]
        
        ITERATE --> CHECK{fd == server_fd?}
        
        CHECK -->|Yes| ACCEPT["acceptNewClient()"]
        ACCEPT --> A1["accept() → new_fd"]
        A1 --> A2["fcntl(new_fd, O_NONBLOCK)"]
        A2 --> A3["Add pollfd to _pollfds"]
        A3 --> A4["Create Client(new_fd)"]
        A4 --> A5["Insert into _clients map"]
        
        CHECK -->|No| RECV["handleClientMessage(fd)"]
        RECV --> R1["recv(fd, buffer, 1024)"]
        R1 --> R2{bytes <= 0?}
        R2 -->|Yes| DISC["leaveAllChannels + markForRemove"]
        R2 -->|No| R3["addToBuffer(data)"]
        R3 --> R4["Extract complete lines CRLF"]
        R4 --> R5["parseCommand() for each line"]
        
        A5 --> CLEANUP
        DISC --> CLEANUP
        R5 --> CLEANUP["cleanupClients()"]
        CLEANUP --> POLL
    end

    style START fill:#4CAF50,color:white
    style POLL fill:#2196F3,color:white
    style ACCEPT fill:#FF9800,color:white
    style RECV fill:#FF9800,color:white
    style DISC fill:#F44336,color:white
    style CLEANUP fill:#9C27B0,color:white
```
