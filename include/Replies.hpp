#pragma once

#include <string>

#define SERVER_NAME ":ft_irc.42"
#define SRV_NAME "ft_irc.42"
#define SRV_VERSION "1.0"
#define POSTFIX "\r\n"

#define ERR_NEEDMOREPARAMS(nickname, command) (SERVER_NAME " 461 " + nickname + " " + command + " :Not enough parameters" POSTFIX)
#define ERR_ALREADYREGISTERED(nickname) (SERVER_NAME " 462 " + nickname + " :You may not reregister" POSTFIX)
#define ERR_PASSWDMISMATCH(nickname) (SERVER_NAME " 464 " + nickname + " :Password incorrect" POSTFIX)
#define ERR_NONICKNAMEGIVEN(nickname) (SERVER_NAME " 431 " + nickname + " :No nickname given" POSTFIX)
#define ERR_ERRONEUSNICKNAME(nickname, newNick) (SERVER_NAME " 432 " + nickname + " " + newNick + " :Erroneous nickname" POSTFIX)
#define ERR_NICKNAMEINUSE(nickname, newNick) (SERVER_NAME " 433 " + nickname + " " + newNick + " :Nickname is already in use" POSTFIX)
#define ERR_NOSUCHCHANNEL(nickname, channelName) (SERVER_NAME " 403 " + nickname + " " + channelName + " :No such channel" POSTFIX)
#define ERR_NOTONCHANNEL(nickname, channelName) (SERVER_NAME " 442 " + nickname + " " + channelName + " :You're not on that channel" POSTFIX)
#define ERR_USERONCHANNEL(nickname, target, channelName) (SERVER_NAME " 443 " + nickname + " " + target + " " + channelName + " :is already on channel" POSTFIX)
#define ERR_CHANOPRIVSNEEDED(nickname, channelName) (SERVER_NAME " 482 " + nickname + " " + channelName + " :You're not channel operator" POSTFIX)
#define ERR_USERNOTINCHANNEL(nickname, target, channelName) (SERVER_NAME " 441 " + nickname + " " + target + " " + channelName + " :They aren't on that channel" POSTFIX)
#define ERR_NOSUCHNICK(nickname, target) (SERVER_NAME " 401 " + nickname + " " + target + " :No such nick/channel" POSTFIX)
#define ERR_UNKNOWNMODE(nickname, modechar) (SERVER_NAME " 472 " + nickname + " " + modechar + " :is unknown mode char to me" POSTFIX)
#define ERR_KEYSET(nickname, channelName) (SERVER_NAME " 467 " + nickname + " " + channelName + " :Channel key already set" POSTFIX)
#define ERR_UNKNOWNCOMMAND(nickname, command) (SERVER_NAME " 421 " + nickname + " " + command + " :Unknown command" POSTFIX)

#define ERR_CHANNELISFULL(nickname, channelName) (SERVER_NAME " 471 " + nickname + " " + channelName + " :Cannot join channel (+l)" POSTFIX)
#define ERR_INVITEONLYCHAN(nickname, channelName) (SERVER_NAME " 473 " + nickname + " " + channelName + " :Cannot join channel (+i)" POSTFIX)
#define ERR_BADCHANNELKEY(nickname, channelName) (SERVER_NAME " 475 " + nickname + " " + channelName + " :Cannot join channel (+k)" POSTFIX)
#define ERR_NOTREGISTERED(nickname) (SERVER_NAME " 451 " + nickname + " :You have not registered" POSTFIX)
#define ERR_NORECIPIENT(nickname, command) (SERVER_NAME " 411 " + nickname + " :No recipient given (" + command + ")" POSTFIX)
#define ERR_NOTEXTTOSEND(nickname) (SERVER_NAME " 412 " + nickname + " :No text to send" POSTFIX)
#define ERR_CANNOTSENDTOCHAN(nickname, channelName) (SERVER_NAME " 404 " + nickname + " " + channelName + " :Cannot send to channel" POSTFIX)

#define RPL_NOTOPIC(nickname, channelName) (SERVER_NAME " 331 " + nickname + " " + channelName + " :No topic is set" POSTFIX)
#define RPL_TOPIC(nickname, channelName, topic) (SERVER_NAME " 332 " + nickname + " " + channelName +  " :" + topic + POSTFIX)
#define RPL_NAMREPLY(nickname, channelName, namesList) (SERVER_NAME " 353 " + nickname + " = " + channelName + " :" + namesList + POSTFIX)
#define RPL_ENDOFNAMES(nickname, channelName) (SERVER_NAME " 366 " + nickname + " " + channelName + " :End of /NAMES list" POSTFIX)
#define RPL_INVITING(nickname, target, channelName) (SERVER_NAME " 341 " + nickname + " " + target + " " + channelName + POSTFIX)
#define RPL_CHANNELMODEIS(nickname, channelName, modes) (SERVER_NAME " 324 " + nickname + " " + channelName + " " + modes + POSTFIX)
#define RPL_WELCOME(nickname, user, host) (SERVER_NAME " 001 " + nickname + " :Welcome to the FT_IRC Network, " + nickname + "!" + user + "@" + host + POSTFIX)
#define RPL_YOURHOST(nickname) (SERVER_NAME " 002 " + nickname + " :Your host is " SRV_NAME ", running version " SRV_VERSION POSTFIX)
#define RPL_CREATED(nickname) (SERVER_NAME " 003 " + nickname + " :This server was created " __DATE__ POSTFIX)
#define RPL_MYINFO(nickname) (SERVER_NAME " 004 " + nickname + " " SRV_NAME " " SRV_VERSION " - itkol" POSTFIX)
#define RPL_PONG(token) (SERVER_NAME " PONG :" + token + POSTFIX)

#define PART_MSG(nickname, username, hostname, channelName, reason) (":" + nickname + "!" + username + "@" + hostname + " PART " + channelName + " :" + reason + POSTFIX)
#define JOIN_MSG(nickname, user, hostname, channelName) (":" + nickname + "!" + user + "@" + hostname + " JOIN " + channelName + POSTFIX)
#define KICK_MSG(nickname, username, hostname, channelName, target, reason) (":" + nickname + "!" + username + "@" + hostname + " KICK " + channelName + " " + target +  " :" + reason + POSTFIX)
#define INVITE_MSG(nickname, username, hostname, target, channelName) (":" + nickname + "!" + username + "@" + hostname + " INVITE " + target + " :" + channelName + POSTFIX)
#define TOPIC_MSG(nickname, username, hostname, channelName, topic) (":" + nickname + "!" + username + "@" + hostname + " TOPIC " + channelName + " :" + topic + POSTFIX)
#define MODE_MSG(nickname, username, hostname, channelName, modes, args) (":" + nickname + "!" + username + "@" + hostname + " MODE " + channelName + " " + modes + args + POSTFIX)
#define QUIT_MSG(nickname, username, hostname, reason) (":" + nickname + "!" + username + "@" + hostname + " QUIT :Quit: " + reason + POSTFIX)

#define ERROR_MSG(hostname, reason) ("ERROR :Closing Link: " + hostname + " (" + reason + ")" POSTFIX)