#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cctype>
#include <cstddef>
#include <string>
#include <sstream>

void	modeCommand(Server &server, Client* client, std::vector<std::string> &args) {
	std::string nickname = client->getNickname();

	if(args.empty()) {
		client->reply(ERR_NEEDMOREPARAMS(nickname, "MODE"));
		return;
	}
	std::string target = args[0];
	if (target[0] != '#' && target[0] != '&')
		return;
	Channel *channel = server.getChannel(target);
	if (!channel) {
		client->reply(ERR_NOSUCHCHANNEL(nickname, target));
		return;
	}
	if (args.size() == 1) {
		std::string modesActive = "+";
		std::string parameters = "";
		if (channel->isInviteOnly())
			modesActive += "i";
		if (channel->isTopicRestricted())
			modesActive += "t";
		if (channel->isKeyRequired()) {
			modesActive += "k";
			parameters += " *";		
		}
		if (channel->isLimitRequired()) {
			modesActive += "l";
			std::stringstream ss;
			ss << channel->getUserLimit();
			parameters += " " + ss.str();
		}
		if (modesActive == "+")
			modesActive = "";
		client->reply(RPL_CHANNELMODEIS(nickname, target, modesActive + parameters));
		return;
	}
	if (!channel->isMember(client)) {
		client->reply(ERR_NOTONCHANNEL(nickname, target));
		return;
	}
	if (!channel->isOperator(client)) {
		client->reply(ERR_CHANOPRIVSNEEDED(nickname, target));
		return;
	}
	std::string modes = args[1];
	size_t argsIdx = 2;
	bool modesStatus = true;
	std::string appliedModes = "";
	std::string appliedArgs = "";
	char lastSign = '\0';
	// i, t, k, l, o
	for (size_t x = 0; x < modes.length(); ++x) {
		char M = modes[x];
		if (M == '+') {
			modesStatus = true;
			continue;
		}
		if (M == '-') {
			modesStatus = false;
			continue;
		}

		// +i
		if (M == 'i') {
			if (channel->isInviteOnly() != modesStatus) {
				channel->setInviteOnly(modesStatus);
				char currSign = modesStatus ? '+' : '-';
				if (lastSign != currSign) {
					appliedModes += currSign;
					lastSign = currSign;
				}
				appliedModes += "i";
			}
		}
		// +t
		else if (M == 't') {
			if (channel->isTopicRestricted() != modesStatus) {
				channel->setTopicRestricted(modesStatus);
				char currSign = modesStatus ? '+' : '-';
				if (lastSign != currSign) {
					appliedModes += currSign;
					lastSign = currSign;
				}
				appliedModes += "t";
			}
		}
		// +k
		else if (M == 'k') {
			if (modesStatus) {
				if (argsIdx < args.size() && !args[argsIdx].empty()) {
					if (channel->isKeyRequired()) {
						client->reply(ERR_KEYSET(nickname, target));
						argsIdx++;
					}
					else {
						channel->setKeyRequired(modesStatus);
						channel->setPassword(args[argsIdx]);
						char currSign = modesStatus ? '+' : '-';
						if (lastSign != currSign) {
							appliedModes += currSign;
							lastSign = currSign;
						}
						appliedModes += "k";
						appliedArgs += " " + args[argsIdx];
						argsIdx++;
					}
				}
				else {
					client->reply(ERR_NEEDMOREPARAMS(nickname, "MODE +k"));
				}
			}
			else {
				if (argsIdx < args.size() && !args[argsIdx].empty()){
					if (channel->isKeyRequired()) {
						if (args[argsIdx] == channel->getPassword()) {
							channel->setKeyRequired(modesStatus);
							channel->setPassword("");
							char currSign = modesStatus ? '+' : '-';
							if (lastSign != currSign) {
								appliedModes += currSign;
								lastSign = currSign;
							}
							appliedModes += "k";
							appliedArgs += " " + args[argsIdx];
						}
					}
					argsIdx++;
				}
				else 
					client->reply(ERR_NEEDMOREPARAMS(nickname, "MODE -k"));
			}
		}
		// +l
		else if (M == 'l') {
			if (modesStatus) {
				if (argsIdx < args.size() && !args[argsIdx].empty()) {
					std::istringstream iss(args[argsIdx]);
					int limit;
					if (iss >> limit && limit > 0) {
						if (!channel->isLimitRequired() || channel->getUserLimit() != static_cast<size_t>(limit)) {
							channel->setLimitRequired(modesStatus);
							channel->setUserLimit(limit);
							char currSign = modesStatus ? '+' : '-';
							if (lastSign != currSign) {
								appliedModes += currSign;
								lastSign = currSign;
							}
							appliedModes += "l";
							appliedArgs += " " + args[argsIdx];
						}
					}
					argsIdx++;
				}
				else {
					client->reply(ERR_NEEDMOREPARAMS(nickname, "MODE +l"));
				}
			}
			else {
				if (channel->isLimitRequired()) {
					channel->setLimitRequired(modesStatus);
					char currSign = modesStatus ? '+' : '-';
					if (lastSign != currSign) {
						appliedModes += currSign;
						lastSign = currSign;
					}
					appliedModes += "l";
				}
			}
		}
		// +o
		else if (M == 'o') {
			if (argsIdx < args.size() && !args[argsIdx].empty()) {
				std::string targetClient = args[argsIdx++];
				Client *tClient = server.getClient(targetClient);
				if (tClient && channel->isMember(tClient)) {
					if (modesStatus && !channel->isOperator(tClient)) {
						channel->addOperator(tClient);
						char currSign = modesStatus ? '+' : '-';
						if (lastSign != currSign) {
							appliedModes += currSign;
							lastSign = currSign;
						}
						appliedModes += "o";
						appliedArgs += " " + targetClient;
					}
					else if (!modesStatus && channel->isOperator(tClient)) {
						channel->removeOperator(tClient);
						char currSign = modesStatus ? '+' : '-';
						if (lastSign != currSign) {
							appliedModes += currSign;
							lastSign = currSign;
						}
						appliedModes += "o";
						appliedArgs += " " + targetClient;
					}
				}
				else 
					client->reply(ERR_USERNOTINCHANNEL(nickname, targetClient, target));
			}
			else {
				std::string modeS = modesStatus ? "MODE +o" : "MODE -o";
				client->reply(ERR_NEEDMOREPARAMS(nickname, modeS));
			}
		}
		else {
			std::string unknownChar(1, M);
			client->reply(ERR_UNKNOWNMODE(nickname, unknownChar));
		}
	}
	if (!appliedModes.empty()) {
		channel->broadcast(MODE_MSG(nickname, client->getUsername(), client->getHostname(), target, appliedModes, appliedArgs));
	}
}