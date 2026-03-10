#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>
#include <vector>

void	quitCommand(Server &server, Client* client, std::vector<std::string> &args) {
	std::string reason = "Client Quit";
	if (!args.empty())
		reason = args[0];
	std::string nickname = client->getNickname();
	std::vector<std::string> channelsToleave = client->getChannels();
	for (size_t x = 0; x < channelsToleave.size(); ++x) {
		std::string channelName = channelsToleave[x];
		Channel *channel = server.getChannel(channelName);
		if (channel) {
			channel->broadcastExcept(QUIT_MSG(nickname, client->getUsername(), client->getHostname(), reason), client);
			channel->removeMember(client);
			client->removeChannel(channelName);
			if (channel->getMemberSize() == 0)
				server.removeChannel(channelName);
		}
	}
	client->reply(ERROR_MSG(client->getHostname(), reason));
	server.markClientForRemove(client->getFd());
	std::cout << "Client " << client->getFd() << " disconnected via QUIT." << std::endl;
}