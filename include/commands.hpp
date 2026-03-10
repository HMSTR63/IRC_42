#pragma once

#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"

void	leaveAllChannels(Server& server, Client* client);
void	joinCommand(Server &server, Client* client, std::vector<std::string> &args);
void	partCommand(Server &server, Client* client, std::vector<std::string> &args);
void	kickCommand(Server &server, Client* client, std::vector<std::string> &args);
void	inviteCommand(Server &server, Client* client, std::vector<std::string> &args);
void	topicCommand(Server &server, Client* client, std::vector<std::string> &args);
void	modeCommand(Server &server, Client* client, std::vector<std::string> &args);
void	quitCommand(Server &server, Client* client, std::vector<std::string> &args);
void	privmsgCommand(Server &server, Client* client, std::vector<std::string> &args);
void	noticeCommand(Server &server, Client* client, std::vector<std::string> &args);