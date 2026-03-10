# High-Level Architecture

```mermaid
graph TB
    subgraph "main.cpp"
        A["main(port, password)"] --> B["Server(port, password)"]
        B --> C["server.run()"]
    end

    subgraph "Server Core"
        C --> D["poll() Event Loop"]
        D -->|"New connection on server_fd"| E["acceptNewClient()"]
        D -->|"Data on client_fd"| F["handleClientMessage()"]
        E --> G["Client added to _clients map"]
        F --> H["parseCommand()"]
        H --> I["executeCommand()"]
    end

    subgraph "Data Structures"
        J["_pollfds: vector&lt;pollfd&gt;"]
        K["_clients: map&lt;fd, Client&gt;"]
        L["_channels: map&lt;name, Channel*&gt;"]
    end

    G --> J
    G --> K
    I --> L

    style A fill:#4CAF50,color:white
    style D fill:#2196F3,color:white
    style E fill:#FF9800,color:white
    style F fill:#FF9800,color:white
    style I fill:#9C27B0,color:white
```
