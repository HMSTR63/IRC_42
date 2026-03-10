#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>


void	partCommand(Server &server, Client *client, std::vector<std::string> &args) {
	std::string nickname = client->getNickname();
	if (args.empty()) {
		client->reply(ERR_NEEDMOREPARAMS(nickname, "PART"));
		return;
	}
	std::vector<std::string> channels = server.splitString(args[0], ',');
	std::string reason = (args.size() > 1) ? args[1] : nickname;
	for (size_t x = 0; x < channels.size(); ++x) {
		std::string channelName = channels[x];
		if (channelName.empty() || (channelName[0] != '#' && channelName[0] != '&'))
		{
			client->reply(ERR_NOSUCHCHANNEL(nickname, channelName));
			continue;
		}
		Channel *channel = server.getChannel(channelName);
		if (!channel) {
			client->reply(ERR_NOSUCHCHANNEL(nickname, channelName));
			continue;
		}
		if (!channel->isMember(client)) {
			client->reply(ERR_NOTONCHANNEL(nickname, channelName));
			continue;
		}
		channel->broadcast(PART_MSG(nickname, client->getUsername(), client->getHostname(), channelName, reason));
		channel->removeMember(client);
		client->removeChannel(channelName);
		if (channel->getMemberSize() == 0) {
			server.removeChannel(channelName);
		}
	}
}