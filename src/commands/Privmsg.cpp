#include "../../include/commands.hpp"
#include "../../include/Replies.hpp"
#include <cstddef>
#include <string>

void privmsgCommand(Server &server, Client* client, std::vector<std::string> &args)
{
	std::string nick = client->getNickname();
    if (args.empty()) {
        client->reply(ERR_NORECIPIENT(nick, "PRIVMSG"));
        return;
    }
    if (args.size() == 1) {
        client->reply(ERR_NOTEXTTOSEND(nick));
        return;
    }

    std::string target = args[0];

    std::string message = args[1];

    std::string fullMsg = ":" + nick + "!" + client->getUsername() + "@" + client->getHostname() + " PRIVMSG " + target + " :" + message + "\r\n";

    if (target[0] == '#' || target[0] == '&') {
        Channel *channel = server.getChannel(target);
        if (!channel) {
            client->reply(ERR_NOSUCHNICK(nick, target));
            return;
        }
        if (!channel->isMember(client)) {
            client->reply(ERR_CANNOTSENDTOCHAN(nick, target));
            return;
        }
        channel->broadcastExcept(fullMsg, client);
    } else {
        Client *targetClient = server.getClient(target);
        if (!targetClient) {
            client->reply(ERR_NOSUCHNICK(nick, target));
            return;
        }
        targetClient->reply(fullMsg);
    }
}
