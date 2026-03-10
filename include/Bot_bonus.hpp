#pragma once

#include <string>
#include <vector>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <sstream>
#include <algorithm>

class Bot {
	private:
		int													_sockfd;	
		int													_serverPort;
		std::string											_nick;
		std::string											_serverIP;
		std::string											_password;
		std::vector<std::string>							_channels;
		std::vector<std::string>							_badWords;
		std::map<std::string, std::pair<std::string, int> >	_userMessages;
		
		void	sendMessage(const std::string& msg);
		void	sendToChannel(const std::string& channel, const std::string& msg);
		void	authenticate();
		void	joinChannels();

		void	handleMessage(const std::string& raw);
		void	moderate(const std::string& channel, const std::string& sender,
                  const std::string& message);
		void	cmdHelp(const std::string& channel,
			const std::string& sender);
		void	cmdKick(const std::string& channel,
			const std::string& sender, const std::string& target);

	public:
		Bot(const std::string& ip, int port,
			const std::string& pass);
		~Bot();
		void	connect();
		void	run();  // could be the main loop to read and react
		void	addChannel(const std::string& channel);
		void	addBadWord(const std::string& word);
};
