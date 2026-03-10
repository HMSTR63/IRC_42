#ifndef SERVER_HPP
#define SERVER_HPP


#include <iostream>
#include <string>
#include <sys/socket.h>   // socket(), bind(), listen(), accept()
#include <netinet/in.h>   // struct sockaddr_in
#include <arpa/inet.h>    // htons()
#include <unistd.h>       // close
#include <poll.h>         // poll(), struct pollfd
#include <fcntl.h>        // fcntl(), F_SETFL, O_NONBLOCK
#include <vector>         // std::vector for dynamic pollfd array
#include <sstream>
#include <csignal>
#include <cstring>       // memset
#include <map>           // std::map




#include "Client.hpp"
#include "Channel.hpp"

class Server
{
    private:
		unsigned short					_port;
		int								_server_Socket_fd;
		std::string						_password;
		std::vector<struct pollfd>		_pollfds; // all fds (server + clients)
		std::map<int, Client>			_clients;      // map fd to Client
		static bool						_running;                // static so the signal handler can access it
		std::map<std::string, Channel*>	_channels;
		std::vector<int>				_clientsToRemove;

		void	acceptNewClient();
		void	handleClientMessage(int fd);
		void	removeClient(int fd);
		void	parseCommand(int fd, std::string command);
		void	executeCommand(int fd, std::string command, std::vector<std::string> args);
		
	public:
		Server(unsigned short port, std::string password);
		~Server();

		void			run();
		static void		signalHandler(int signum);
		Channel			*getChannel(std::string &name);
		Client			*getClient(std::string &name);
		Channel			*createChannel(std::string name, std::string key, Client *creator);
		void			removeChannel(const std::string &name);
		void			markClientForRemove(int fd);
		void			cleanupClients();
		
		std::vector<std::string>	splitString(const std::string &s, char d);
};

#endif