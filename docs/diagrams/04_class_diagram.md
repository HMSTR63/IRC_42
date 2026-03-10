# Class Diagram - Data Model

```mermaid
classDiagram
    class Server {
        -unsigned short _port
        -int _server_Socket_fd
        -string _password
        -vector~pollfd~ _pollfds
        -map~int, Client~ _clients
        -map~string, Channel*~ _channels
        -vector~int~ _clientsToRemove
        -static bool _running
        -acceptNewClient()
        -handleClientMessage(int fd)
        -removeClient(int fd)
        -parseCommand(int fd, string cmd)
        -executeCommand(int fd, string cmd, vector args)
        +run()
        +getChannel(string name) Channel*
        +getClient(string name) Client*
        +createChannel(string, string, Client*) Channel*
        +removeChannel(string name)
        +markClientForRemove(int fd)
        +cleanupClients()
    }

    class Client {
        -int _fd
        -string _nickname
        -string _username
        -string _hostname
        -string _realname
        -string _buffer
        -bool _isRegistered
        -bool _hasGivenPassword
        -vector~string~ _joinedChannels
        +getFd() int
        +getNickname() string
        +isRegistered() bool
        +hasGivenPassword() bool
        +addToBuffer(string)
        +reply(string msg)
        +addChannel(string)
        +removeChannel(string)
    }

    class Channel {
        -string _name
        -string _topic
        -string _password
        -bool _inviteOnly
        -bool _topicRestricted
        -bool _keyRequired
        -bool _limitRequired
        -size_t _userLimit
        -map~int, Client*~ _members
        -set~Client*~ _operators
        -set~Client*~ _invited
        +addMember(Client*)
        +removeMember(Client*)
        +addOperator(Client*)
        +isOperator(Client*) bool
        +inviteUser(Client*)
        +broadcast(string)
        +broadcastExcept(string, Client*)
    }

    Server "1" --> "*" Client : manages
    Server "1" --> "*" Channel : owns
    Channel "*" --> "*" Client : has members
```
