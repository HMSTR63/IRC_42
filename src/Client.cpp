#include "../include/Client.hpp"
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <vector>

Client::Client(int fd): _fd(fd), _nickname(""), _username(""), _hostname(""), _realname(""), _isRegistered(false), _hasGivenPassword(false) {}

Client::~Client() {}

int Client::getFd() const {
    return _fd;
}

void Client::setNickname(std::string const &nickname) { _nickname = nickname; }
void Client::setUsername(std::string const &username) { _username = username; }
void Client::setHostname(std::string const &hostname) { _hostname = hostname; }
void Client::setRealname(std::string const &realname) { _realname = realname; }
void Client::setHasGivenPassword(bool hasGivenPassword) { _hasGivenPassword = hasGivenPassword; }
void Client::setIsRegistered(bool isRegistered) { _isRegistered = isRegistered; }

std::string Client::getNickname() const { return _nickname; }
std::string Client::getUsername() const { return _username; }
std::string Client::getHostname() const { return _hostname; }
std::string Client::getRealname() const { return _realname; }
std::vector<std::string> Client::getChannels() const { return _joinedChannels; }
bool Client::hasGivenPassword() const { return _hasGivenPassword; }
bool Client::isRegistered() const { return _isRegistered; }

std::string &Client::getBuffer() { return _buffer; }
void Client::addToBuffer(std::string const &str) { _buffer += str; }
void Client::clearBuffer() { _buffer.clear(); }


void Client::addChannel(std::string const &channelName) {
    this->_joinedChannels.push_back(channelName);
}

void Client::removeChannel(std::string const &channelName) {
    std::vector<std::string>::iterator it;
    
    for (it = this->_joinedChannels.begin(); it != this->_joinedChannels.end(); ++it) {
        if (*it == channelName) {
            this->_joinedChannels.erase(it);
            break;
        }
    }
}

void	Client::reply(const std::string &msg) {
	if (send(this->_fd, msg.c_str(), msg.length(), 0) == -1)
		std::cerr << "send() failed for client fd " << this->_fd << std::endl;
}