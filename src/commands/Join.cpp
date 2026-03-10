#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>
#include <sys/socket.h>
#include <vector>

void	leaveAllChannels(Server& server, Client* client) {
	std::string nickname = client->getNickname();
	std::vector<std::string> channelsToleave = client->getChannels();
	for (size_t x = 0; x < channelsToleave.size(); ++x) {
		std::string channelName = channelsToleave[x];
		Channel *channel = server.getChannel(channelName);
		if (channel) {
			std::string reason = "Left all channels";
			channel->broadcast(PART_MSG(nickname, client->getUsername(), client->getHostname(), channelName, reason));
			channel->removeMember(client);
			client->removeChannel(channelName);
			if (channel->getMemberSize() == 0)
				server.removeChannel(channelName);
		}
	}
}

void joinCommand(Server &server, Client *client, std::vector<std::string> &args) {
	std::string nickname = client->getNickname();

	if (args.empty()) {
		client->reply(ERR_NEEDMOREPARAMS(nickname, "JOIN"));
		return;
	}
	if (args[0] == "0") {
		leaveAllChannels(server, client);
		return;
	}
	std::vector<std::string> channels = server.splitString(args[0], ',');
	std::vector<std::string> keys;
	if (args.size() > 1)
		keys = server.splitString(args[1], ',');
	for (size_t x = 0; x < channels.size(); ++x) {
		std::string channelName = channels[x];
		std::string key = (x < keys.size()) ? keys[x] : "";
		if (channelName.length() < 2 || (channelName[0] != '#' && channelName[0] != '&'))
		{
			client->reply(ERR_NOSUCHCHANNEL(nickname, channelName));
			continue;
		}
		Channel* channel = server.getChannel(channelName);
		if (!channel)
			channel = server.createChannel(channelName, key, client);
		else {
			if (channel->isMember(client))
				continue;
			if (channel->isInviteOnly() && !channel->isInvited(client))
			{
				client->reply(ERR_INVITEONLYCHAN(nickname, channelName));
				continue;
			}
			if (channel->isKeyRequired() && channel->getPassword() != key)
			{
				client->reply(ERR_BADCHANNELKEY(nickname, channelName));
				continue;
			}
			if (channel->isLimitRequired() && channel->getMemberSize() >= channel->getUserLimit())
			{
				client->reply(ERR_CHANNELISFULL(nickname, channelName));
				continue;
			}
			channel->addMember(client);
			if (channel->isInvited(client))
				channel->removeInvite(client);
		}
		client->addChannel(channelName);
		std::string joinMsg = JOIN_MSG(nickname, client->getUsername(), client->getHostname(), channelName);
		channel->broadcast(joinMsg);
		if (channel->getTopic().empty()) 
			client->reply(RPL_NOTOPIC(nickname, channelName));
		else 
			client->reply(RPL_TOPIC(nickname, channelName, channel->getTopic()));
		std::string memberList = channel->getClientList();
		client->reply(RPL_NAMREPLY(nickname, channelName, memberList));
		client->reply(RPL_ENDOFNAMES(nickname, channelName));
	}
}