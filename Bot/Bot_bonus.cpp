#include "../include/Bot_bonus.hpp"

Bot::Bot(const std::string& ip, int port, const std::string& pass)
    : _serverPort(port), _nick("ModBot"), _serverIP(ip), _password(pass) {
    _sockfd = -1;
}

Bot::~Bot() {
    if (_sockfd != -1)
        close(_sockfd);
}

void Bot::addChannel(const std::string& channel) {
    _channels.push_back(channel);
}

void Bot::addBadWord(const std::string& word) {
    _badWords.push_back(word);
}

void Bot::run() {
    char buffer[4096];
    std::string leftover;

    std::cout << "Bot: Running..." << std::endl;
    while (true) {
        int bytes = recv(_sockfd, buffer, sizeof(buffer) - 1, 0);
        if (bytes <= 0) {
            std::cout << "Bot: Connection closed by server." << std::endl;
            break;
        }
        buffer[bytes] = '\0';
        leftover += buffer;

        size_t pos;
        while ((pos = leftover.find("\r\n")) != std::string::npos) {
            std::string line = leftover.substr(0, pos);
            leftover.erase(0, pos + 2);
			/* i would monitor spam and word detection here*/
            handleMessage(line);
        }
    }
}

void Bot::connect() {
    _sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (_sockfd < 0)
        throw std::runtime_error("Bot: socket creation failed");

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(_serverPort);
    inet_pton(AF_INET, _serverIP.c_str(), &serv_addr.sin_addr);

    std::cout << "Bot: Connecting to " << _serverIP << ":" << _serverPort << "..." << std::endl;
    if (::connect(_sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        throw std::runtime_error("Bot: connection failed");

    authenticate();
    joinChannels();
}

void Bot::authenticate() {
    std::cout << "Bot: Authenticating..." << std::endl;
    sendMessage("PASS " + _password + "\r\n");
    sendMessage("NICK " + _nick + "\r\n");
    sendMessage("USER modbot 0 * :Moderation Bot\r\n");
}

void Bot::sendToChannel(const std::string& channel, const std::string& msg) {
    sendMessage("PRIVMSG " + channel + " :" + msg + "\r\n");
}

void Bot::joinChannels() {
    for (size_t i = 0; i < _channels.size(); i++) {
        std::cout << "Bot: Joining channel " << _channels[i] << "..." << std::endl;
        sendMessage("JOIN " + _channels[i] + "\r\n");
		sendToChannel(_channels[i], "Try !help");
    }
}

void Bot::sendMessage(const std::string& msg) {
    std::cout << "Bot: Sending: " << msg;
	send(_sockfd, msg.c_str(), msg.size(), 0);
}

void Bot::handleMessage(const std::string& raw) {
    if (raw.find("PRIVMSG") == std::string::npos || raw[0] != ':') return;

    // Bug fix #1: guard against messages without '!' (e.g. server PINGs/NOTICEs)
    size_t exclamPos = raw.find('!');
    if (exclamPos == std::string::npos) return;
    std::string sender = raw.substr(1, exclamPos - 1);
    if (sender == _nick) return;

    size_t chanStart = raw.find("PRIVMSG ") + 8;
    size_t chanEnd = raw.find(' ', chanStart);
    std::string channel = raw.substr(chanStart, chanEnd - chanStart);

    size_t colonPos = raw.find(':', chanEnd);
    if (colonPos == std::string::npos) return;
    std::string message = raw.substr(colonPos + 1);

    if (message == "!help") return cmdHelp(channel, sender);

    std::string cmd, target;
    std::stringstream ss(message);
    if (ss >> cmd >> target && cmd == "!kick")
        cmdKick(channel, sender, target);
    else
        moderate(channel, sender, message);
}

void Bot::moderate(const std::string& channel, const std::string& sender, const std::string& message) {
    // Bug fix #2: case-insensitive bad word detection
    std::string lowerMsg = message;
    for (size_t i = 0; i < lowerMsg.size(); ++i)
        lowerMsg[i] = std::tolower((unsigned char)lowerMsg[i]);

    for (size_t i = 0; i < _badWords.size(); ++i) {
        if (lowerMsg.find(_badWords[i]) != std::string::npos) {
            sendMessage("KICK " + channel + " " + sender + " :Language policy violation\r\n");
            return;
        }
    }

    // Bug fix #3: track spam per user+channel key to avoid cross-channel false positives
    std::string key = sender + ":" + channel;
    std::pair<std::string, int>& state = _userMessages[key];
    if (state.first == message) {
        if (++state.second >= 3) {
            sendMessage("KICK " + channel + " " + sender + " :Spamming detected\r\n");
            state.second = 0;
        }
    } else {
        state = std::make_pair(message, 1);
    }
}

void Bot::cmdHelp(const std::string& channel, const std::string& sender) {
    (void)sender;
    sendToChannel(channel, "I am a moderation bot. I detect spam and bad words.");
    sendToChannel(channel, "Available commands: !help, !kick <nick>");
}

void Bot::cmdKick(const std::string& channel, const std::string& sender, const std::string& target) {
    sendMessage("KICK " + channel + " " + target + " :Kicked by ModBot on behalf of " + sender + "\r\n");
}
