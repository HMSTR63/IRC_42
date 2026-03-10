#include "../include/Channel.hpp"
#include "../include/Client.hpp"
#include <cstddef>
#include <string>
#include <sys/socket.h>

Channel::Channel() 
    : _name(""), 
      _topic(""), 
      _topicSetter(""), 
      _password(""), 
      _topicTime(0),
      _inviteOnly(false), 
      _topicRestricted(true), 
      _keyRequired(false), 
      _limitRequired(false), 
      _userLimit(0) 
{
}

Channel::Channel(const std::string& name, Client* creator) 
    : _name(name), 
      _topic(""), 
      _topicSetter(""), 
      _password(""), 
      _topicTime(0),
      _inviteOnly(false), 
      _topicRestricted(true),
      _keyRequired(false), 
      _limitRequired(false), 
      _userLimit(0) 
{
    if (creator) {
        this->_members[creator->getFd()] = creator;
        
        this->_operators.insert(creator);
    }
}

Channel::~Channel() {
    this->_members.clear();
    this->_operators.clear();
    this->_invited.clear();
}

std::string Channel::getName() const {
	return this->_name;
}

std::string Channel::getTopic() const {
	return this->_topic;
}

std::string Channel::getPassword() const {
	return this->_password;
}

size_t Channel::getMemberSize() const {
	return this->_members.size();
}

size_t Channel::getUserLimit() const {
	return this->_userLimit;
}

bool Channel::isEmpty() const {
	return this->_members.empty();
}

bool Channel::isFull() const {
	return (this->_limitRequired && this->_members.size() >= this->_userLimit);
}

bool Channel::isInviteOnly() const {
	return this->_inviteOnly;
}

bool Channel::isTopicRestricted() const {
	return this->_topicRestricted;
}

bool Channel::isKeyRequired() const {
	return this->_keyRequired;
}

bool Channel::isLimitRequired() const {
	return this->_limitRequired;
}

void Channel::setName(const std::string &name) {
	this->_name = name;
}

void Channel::setTopic(const std::string &topic, const std::string &setterName) {
	this->_topicSetter = setterName;
	this->_topic = topic;
	this->_topicTime = time(NULL);
}

void Channel::setPassword(const std::string &password) {
	this->_password = password;
}

void Channel::setUserLimit(size_t limit) {
	this->_userLimit = limit;
}

void Channel::setInviteOnly(bool state) {
	this->_inviteOnly = state;
}

void Channel::setTopicRestricted(bool state) {
	this->_topicRestricted = state;
}

void Channel::setKeyRequired(bool state) {
	this->_keyRequired = state;
}

void Channel::setLimitRequired(bool state) {
	this->_limitRequired = state;
}

void Channel::addMember(Client* c) {
	if (!c)
		return;
	
	this->_members[c->getFd()] = c;
	this->_invited.erase(c);
}

void Channel::removeMember(Client* c) {
	if (!c)
		return;

	this->_members.erase(c->getFd());
	this->_invited.erase(c);
	this->_operators.erase(c);
}

void Channel::addOperator(Client* c) {
	if (!c)
		return;

	this->_operators.insert(c);
}

void Channel::removeOperator(Client* c) {
	if (!c)
		return;

	this->_operators.erase(c);
}

bool Channel::isOperator(Client* c) const {
	if (!c)
		return false;

	return (this->_operators.find(c) != this->_operators.end());
}

void Channel::inviteUser(Client* c) {
	if (!c)
		return;

	this->_invited.insert(c);
}

void Channel::removeInvite(Client* c) {
	if (!c)
		return;
	this->_invited.erase(c);
}

bool Channel::isInvited(Client* c) const {
	if (!c)
		return false;

	return (this->_invited.find(c) != this->_invited.end());
}

bool Channel::isMember(Client* c) const {
	return (this->_members.find(c->getFd()) != this->_members.end());
}

void Channel::broadcast(const std::string &message) {
	std::map<int, Client*>::iterator it;
	for (it = _members.begin(); it != _members.end(); ++it) {
		if (it->second)
			send(it->first, message.c_str(), message.length(), 0);
	}
}

void Channel::broadcastExcept(const std::string &message, Client* sender) {
	std::map<int, Client*>::iterator it;
	for (it = _members.begin(); it != _members.end(); ++it) {
		if (it->second) {
			if (it->second != sender)
				send(it->first, message.c_str(), message.length(), 0);
		}
	}
}

std::string Channel::getClientList() const {
	std::string list = "";
	std::map<int, Client*>::const_iterator it;
	for (it = this->_members.begin(); it != this->_members.end(); ++it) {
		Client *member = it->second;
		if (!list.empty())
			list += " ";
		if (this->isOperator(member))
			list += "@";
		list += member->getNickname();
	}
	return list;
}