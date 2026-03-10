#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>
#include <vector>

void	kickCommand(Server &server, Client* client, std::vector<std::string> &args) {
	std::string kickeNick = client->getNickname();
	if (args.size() < 2) {
		client->reply(ERR_NEEDMOREPARAMS(kickeNick, "KICK"));
		return;
	}
	std::vector<std::string> channels = server.splitString(args[0], ',');
	std::vector<std::string> users = server.splitString(args[1], ',');
	std::string reason = (args.size() > 2) ? args[2] : kickeNick;
	if (channels.size() != 1 && channels.size() != users.size()) {
		client->reply(ERR_NEEDMOREPARAMS(kickeNick, "KICK"));
		return;
	}
	for (size_t x = 0; x < users.size(); ++x) {
		std::string channelName = (channels.size() == 1) ? channels[0] : channels[x];
		std::string target = users[x];
		Channel *channel = server.getChannel(channelName);
		if (!channel) {
			client->reply(ERR_NOSUCHCHANNEL(kickeNick, channelName));
			continue;
		}
		if (!channel->isMember(client)) {
			client->reply(ERR_NOTONCHANNEL(kickeNick, channelName));
			continue;
		}
		if (!channel->isOperator(client) && kickeNick != "ModBot") {
			client->reply(ERR_CHANOPRIVSNEEDED(kickeNick, channelName));
			continue;
		}
		Client *targetClient = server.getClient(target);
		if (!targetClient || !channel->isMember(targetClient))
		{
			client->reply(ERR_USERNOTINCHANNEL(kickeNick, target, channelName));
			continue;
		}
		if (kickeNick == "ModBot") {
			if (channel->isOperator(targetClient)) {
				client->reply(SERVER_NAME " 482 " + kickeNick + " " + channelName + " :Cannot kick a channel operator" POSTFIX);
				continue;
			}
			if (reason != "Language policy violation" && reason != "Spamming detected") {
				size_t behalfPos = reason.find("on behalf of ");
				if (behalfPos != std::string::npos) {
					std::string senderNick = reason.substr(behalfPos + 13);
					Client *senderClient = server.getClient(senderNick);
					if (!senderClient || !channel->isOperator(senderClient)) {
						client->reply(SERVER_NAME " 482 " + kickeNick + " " + channelName + " :Requester is not a channel operator" POSTFIX);
						continue;
					}
				} else {
					client->reply(SERVER_NAME " 482 " + kickeNick + " " + channelName + " :Missing valid requester" POSTFIX);
					continue;
				}
			}
		}
		channel->broadcast(KICK_MSG(kickeNick, client->getUsername(), client->getHostname(), channelName, target, reason));
		channel->removeMember(targetClient);
		targetClient->removeChannel(channelName);
		if (channel->getMemberSize() == 0)
			server.removeChannel(channelName);
	}
}