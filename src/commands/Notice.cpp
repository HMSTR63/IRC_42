#include "../../include/commands.hpp"

// NOTICE is identical to PRIVMSG except it MUST NOT generate any
// automatic error replies (RFC 2812 §3.3.2).  This prevents infinite
// loops between bots/services and is also required by DCC workflows
// where clients send status updates via NOTICE.

void	noticeCommand(Server &server, Client* client, std::vector<std::string> &args)
{
	if (args.size() < 2)
		return;

	std::string target = args[0];
	std::string message = args[1];

	std::string fullMsg = ":" + client->getNickname() + "!" + client->getUsername()
		+ "@" + client->getHostname() + " NOTICE " + target + " :" + message + "\r\n";

	if (target[0] == '#' || target[0] == '&') {
		Channel *channel = server.getChannel(target);
		if (!channel)
			return;
		if (!channel->isMember(client))
			return;
		channel->broadcastExcept(fullMsg, client);
	} else {
		Client *targetClient = server.getClient(target);
		if (!targetClient)
			return;
		targetClient->reply(fullMsg);
	}
}
