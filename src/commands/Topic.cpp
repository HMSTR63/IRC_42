#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>

void	topicCommand(Server &server, Client* client, std::vector<std::string> &args) {
	std::string nickname = client->getNickname();
	if (args.empty()) {
		client->reply(ERR_NEEDMOREPARAMS(nickname, "TOPIC"));
		return;
	}
	std::string channelName = args[0];
	Channel *channel = server.getChannel(channelName);
	if (!channel) {
		client->reply(ERR_NOSUCHCHANNEL(nickname, channelName));
		return;
	}
	if (!channel->isMember(client)) {
		client->reply(ERR_NOTONCHANNEL(nickname, channelName));
		return;
	}
	if (args.size() == 1) {
		std::string currTopic = channel->getTopic();
		if (currTopic.empty())
			client->reply(RPL_NOTOPIC(nickname, channelName));
		else 
			client->reply(RPL_TOPIC(nickname, channelName, currTopic));
		return;
	}
	if (channel->isTopicRestricted() && !channel->isOperator(client)) {
		client->reply(ERR_CHANOPRIVSNEEDED(nickname, channelName));
		return;
	}
	std::string newTopic = args[1];
	channel->setTopic(newTopic, nickname);
	channel->broadcast(TOPIC_MSG(nickname, client->getUsername(), client->getHostname(), channelName, newTopic));
}