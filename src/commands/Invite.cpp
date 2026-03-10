#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <string>

void	inviteCommand(Server &server, Client* client, std::vector<std::string> &args) {
	std::string inviterNick = client->getNickname();
	if (args.size() < 2) {
		client->reply(ERR_NEEDMOREPARAMS(inviterNick, "INVITE"));
		return;
	}
	std::string targetNick = args[0];
	std::string channelName = args[1];
	Client *targetClient = server.getClient(targetNick);
	if (!targetClient) {
		client->reply(ERR_NOSUCHNICK(inviterNick, targetNick));
		return;
	}
	Channel *channel = server.getChannel(channelName);
	if (!channel) {
		client->reply(ERR_NOSUCHCHANNEL(inviterNick, channelName));
		return;
	}
	if (!channel->isMember(client)) {
		client->reply(ERR_NOTONCHANNEL(inviterNick, channelName));
		return;
	}
	if (channel->isMember(targetClient)) {
		client->reply(ERR_USERONCHANNEL(inviterNick, targetNick, channelName));
		return;
	}
	if (channel->isInviteOnly() && !channel->isOperator(client)) {
		client->reply(ERR_CHANOPRIVSNEEDED(inviterNick, channelName));
		return;
	}
	channel->inviteUser(targetClient);
	client->reply(RPL_INVITING(inviterNick, targetNick, channelName));
	targetClient->reply(INVITE_MSG(inviterNick, client->getUsername(), client->getHostname(), targetNick, channelName));
}