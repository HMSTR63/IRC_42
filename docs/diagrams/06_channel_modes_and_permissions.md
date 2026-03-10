# Channel Modes & Permissions

```mermaid
graph TB
    subgraph "Channel Modes - MODE command"
        M["MODE #channel +/-flags params"]
        M --> I["+i / -i<br/>Invite Only"]
        M --> T["+t / -t<br/>Topic Restricted"]
        M --> K["+k key / -k key<br/>Channel Key - Password"]
        M --> L["+l N / -l<br/>User Limit"]
        M --> O["+o nick / -o nick<br/>Operator Privilege"]
    end

    subgraph "Channel Permissions"
        OP["Operator - @ prefix"]
        REG2["Regular Member"]
        INV["Invited User"]
        
        OP -->|can| KICK2["KICK users"]
        OP -->|can| SET_MODE["Set channel modes"]
        OP -->|can| SET_TOPIC["Set topic when +t"]
        OP -->|can| INV2["INVITE users when +i"]
        REG2 -->|can| MSG["Send PRIVMSG"]
        REG2 -->|can| SET_TOPIC2["Set topic when -t"]
        INV -->|can| JOIN2["JOIN invite-only channel"]
    end

    style M fill:#FF9800,color:white
    style OP fill:#F44336,color:white
    style REG2 fill:#4CAF50,color:white
    style INV fill:#2196F3,color:white
```
