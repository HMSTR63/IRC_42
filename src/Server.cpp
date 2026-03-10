#include "../include/Server.hpp"
#include "../include/commands.hpp"
#include "../include/Replies.hpp"
#include <cstddef>
#include <stdexcept>
#include <cerrno>
#include <cstdio>
#include <string>
#include <vector>

bool Server::_running = true;

Server::Server(unsigned short port, std::string password): _port(port), _password(password)
{
	int opt = 1;

	// Create server socket
	_server_Socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (_server_Socket_fd == -1)
	{
		throw std::runtime_error("socket() failed");
	}

	// Set socket options (Re-use address)
	if (setsockopt(_server_Socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
	{
		close(_server_Socket_fd);
		throw std::runtime_error("setsockopt() failed");
	}

	// Set server socket to non-blocking mode
	if (fcntl(_server_Socket_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		close(_server_Socket_fd);
		throw std::runtime_error("fcntl() failed");
	}

	
	// bind socket to address and port
	struct sockaddr_in server_address;
	memset(&server_address, 0, sizeof(server_address));
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons(_port);
	server_address.sin_addr.s_addr = INADDR_ANY;

	if (bind(_server_Socket_fd, reinterpret_cast<struct sockaddr *>(&server_address), sizeof(server_address)) == -1)
	{
		close(_server_Socket_fd);
		throw std::runtime_error("bind() failed");
	}

	// Listen for incoming connections
	if (listen(_server_Socket_fd, SOMAXCONN) == -1)
	{
		close(_server_Socket_fd);
		throw std::runtime_error("listen() failed");
	}

	// Add server socket to pollfds
	struct pollfd pfd;
	pfd.fd = _server_Socket_fd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	_pollfds.push_back(pfd);

	std::cout << "Server listening on port " << _port << std::endl;
}

Server::~Server()
{
	// Close all client sockets
	for (std::map<int, Client>::iterator iter = _clients.begin(); iter != _clients.end(); ++iter)
	{
		close(iter->first);
	}
	for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it) {
		delete it->second;
	}
	_channels.clear();
	if (_server_Socket_fd != -1)
		close(_server_Socket_fd);
}

void Server::signalHandler(int signum)
{
	(void)signum;
	_running = false;
}

void Server::acceptNewClient()
{
	struct sockaddr_in client_addr;
	socklen_t client_len = sizeof(client_addr);
	
	// accept the new client connection
	int new_client_fd = accept(_server_Socket_fd, reinterpret_cast<struct sockaddr *>(&client_addr), &client_len);
	if (new_client_fd == -1)
	{
		if (errno != EAGAIN && errno != EWOULDBLOCK)
		{
			std::cerr << "Error: accept() failed" << std::endl;
		}
		return;
	}

	// Set client socket to non-blocking
	if (fcntl(new_client_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cerr << "Error: fcntl() failed for new client" << std::endl;
		close(new_client_fd);
		return;
	}

	// add the client fd to pollfds(server + clients)
	struct pollfd pfd;
	pfd.fd = new_client_fd;
	pfd.events = POLLIN;
	pfd.revents = 0;
	_pollfds.push_back(pfd);


	// extract ip address and create client
	char ip_str[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &(client_addr.sin_addr), ip_str, INET_ADDRSTRLEN);
	
	Client new_client(new_client_fd);
	new_client.setHostname(std::string(ip_str)); // set hostname to the extracted ip address
	_clients.insert(std::make_pair(new_client_fd, new_client)); // key = fd, value = client object

	std::cout << "New client connected. FD: " << new_client_fd << std::endl;
}

void Server::handleClientMessage(int client_fd)
{
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));

	int bytes_received = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
	if (bytes_received <= 0)
	{
		if (bytes_received == 0)
		{
			std::cout << "Client " << client_fd << " disconnected." << std::endl;
		}
		else
		{
			std::cerr << "recv() error for client " << client_fd << std::endl;
		}
		leaveAllChannels(*this, &_clients.at(client_fd));
		markClientForRemove(client_fd);
		return;
	}

	buffer[bytes_received] = '\0';
	_clients.at(client_fd).addToBuffer(buffer);

	std::string &client_buffer = _clients.at(client_fd).getBuffer();
	size_t pos_rn = client_buffer.find("\r\n");
	size_t pos_n = client_buffer.find("\n");
	
	while (pos_rn != std::string::npos || pos_n != std::string::npos)
	{
		std::string command;
		if (pos_rn != std::string::npos && (pos_n == std::string::npos || pos_rn < pos_n))
		{
			command = client_buffer.substr(0, pos_rn);
			client_buffer.erase(0, pos_rn + 2);
		}
		else
		{
			command = client_buffer.substr(0, pos_n);
			client_buffer.erase(0, pos_n + 1);
		}
		
		parseCommand(client_fd, command);

		// If the command caused this client to be removed (e.g. QUIT),
		// stop processing further commands from the buffer immediately.
		bool markedForRemoval = false;
		for (size_t r = 0; r < _clientsToRemove.size(); ++r) {
			if (_clientsToRemove[r] == client_fd) {
				markedForRemoval = true;
				break;
			}
		}
		if (markedForRemoval)
			break;
		
		pos_rn = client_buffer.find("\r\n");
		pos_n = client_buffer.find("\n");
	}
}

void Server::removeClient(int fd)
{
	// Remove from pollfds
	for (std::vector<struct pollfd>::iterator it = _pollfds.begin(); it != _pollfds.end(); ++it)
	{
		if (it->fd == fd)
		{
			_pollfds.erase(it);
			break;
		}
	}

	// Remove from clients map
	_clients.erase(fd);
	close(fd);
}

void Server::parseCommand(int fd, std::string command)
{
	if (command.empty()) return;

	std::istringstream iss(command);
	std::string cmd;
	iss >> cmd;

	std::vector<std::string> args;
	std::string arg;
	while (iss >> arg)
	{
		if (arg[0] == ':') {
			std::string remaining;
			getline(iss, remaining);
			args.push_back(arg.substr(1) + remaining);
			break;
		}
		args.push_back(arg);
	}

	executeCommand(fd, cmd, args);
}

void Server::executeCommand(int fd, std::string command, std::vector<std::string> args)
{
	Client &client = _clients.at(fd);

	if (!client.isRegistered() && command != "PASS"
			&& command != "NICK" && command != "USER"
			&& command != "QUIT") 
	{
		std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
		client.reply(ERR_NOTREGISTERED(nick));
		return;
	}

	if (command == "PASS")
	{
		if (args.empty())
		{
			client.reply(ERR_NEEDMOREPARAMS(client.getNickname(), "PASS"));
			return;
		}
		if (client.hasGivenPassword())
		{
			client.reply(ERR_ALREADYREGISTERED(client.getNickname()));
			return;
		}
		if (args[0] != _password)
		{
			client.reply(ERR_PASSWDMISMATCH(client.getNickname()));
			return;
		}
		client.setHasGivenPassword(true);
	}
	else if (command == "NICK")
	{
		std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
		if (!client.hasGivenPassword()) {
			client.reply(ERR_PASSWDMISMATCH(nick));
			return;
		}
		if (args.empty())
		{
			client.reply(ERR_NONICKNAMEGIVEN(nick));
			return;
		}

		std::string newNick = args[0];

		// RFC 2812 §2.3.1: nickname validation
		// nickname = ( letter / special ) *8( letter / digit / special / "-" )
		// special = "[" / "]" / "\" / "`" / "_" / "^" / "{" / "|" / "}"
		bool nickValid = true;
		if (newNick.empty() || newNick.length() > 9)
			nickValid = false;
		if (nickValid)
		{
			std::string special = "[]\\`_^{|}";
			// First char: letter or special
			char first = newNick[0];
			if (!std::isalpha((unsigned char)first) && special.find(first) == std::string::npos)
				nickValid = false;
			// Remaining: letter, digit, special, or '-'
			for (size_t i = 1; i < newNick.length() && nickValid; ++i)
			{
				char c = newNick[i];
				if (!std::isalpha((unsigned char)c) && !std::isdigit((unsigned char)c)
					&& special.find(c) == std::string::npos && c != '-')
					nickValid = false;
			}
		}
		if (!nickValid)
		{
			client.reply(ERR_ERRONEUSNICKNAME(nick, newNick));
			return;
		}

		// Check for collision
		for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it)
		{
			if (it->second.getNickname() == newNick)
			{
				client.reply(ERR_NICKNAMEINUSE(nick, newNick));
				return;
			}
		}
		client.setNickname(newNick);
		
		if (!client.getUsername().empty() && !client.getRealname().empty() && client.hasGivenPassword() && !client.isRegistered())
		{
			client.setIsRegistered(true);
			client.reply(RPL_WELCOME(client.getNickname(), client.getUsername(), client.getHostname()));
			client.reply(RPL_YOURHOST(client.getNickname()));
			client.reply(RPL_CREATED(client.getNickname()));
			client.reply(RPL_MYINFO(client.getNickname()));
		}
	}
	else if (command == "USER")
	{
		std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
		if (!client.hasGivenPassword()) {
			client.reply(ERR_PASSWDMISMATCH(nick));
			return;
		}
		if (args.size() < 4)
		{
			client.reply(ERR_NEEDMOREPARAMS(nick, "USER"));
			return;
		}
		if (client.isRegistered())
		{
			client.reply(ERR_ALREADYREGISTERED(nick));
			return;
		}
		
		client.setUsername(args[0]);
		client.setRealname(args[3]);

		if (client.getNickname().empty())
			return;

		if (client.hasGivenPassword() && !client.isRegistered())
		{
			client.setIsRegistered(true);
			client.reply(RPL_WELCOME(client.getNickname(), client.getUsername(), client.getHostname()));
			client.reply(RPL_YOURHOST(client.getNickname()));
			client.reply(RPL_CREATED(client.getNickname()));
			client.reply(RPL_MYINFO(client.getNickname()));
		}
	}
	else if (command == "PING")
    {
		if (args.empty())
		{
			std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
			client.reply(ERR_NEEDMOREPARAMS(nick, "PING"));
			return;
		}
		client.reply(RPL_PONG(args[0]));
    }
	else if (command == "PONG")
		return;
	else if (command == "JOIN")
		joinCommand(*this, &client, args);
	else if (command == "PART")
		partCommand(*this, &client, args);
	else if (command == "KICK")
	 	kickCommand(*this, &client, args);
	else if (command == "INVITE")
	 	inviteCommand(*this, &client, args);
	else if (command == "TOPIC")
		topicCommand(*this, &client, args);
	else if (command == "MODE")
		modeCommand(*this, &client, args);
	else if (command == "QUIT")
		quitCommand(*this, &client, args);
	else if (command == "PRIVMSG")
		privmsgCommand(*this, &client, args);
	else if (command == "NOTICE")
		noticeCommand(*this, &client, args);
	else
	{
		std::string nick = client.getNickname().empty() ? "*" : client.getNickname();
        client.reply(ERR_UNKNOWNCOMMAND(nick, command));
	}
}

void Server::run()
{
	signal(SIGINT, signalHandler);
	signal(SIGPIPE, SIG_IGN);
	
	std::cout << "Server running..." << std::endl;

	while (_running)
	{
		if (poll(&_pollfds[0], _pollfds.size(), -1) == -1)
		{
			if (!_running)
				break;
			std::cerr << "Error: poll() failed" << std::endl;
			break;
		}

		for (size_t i = 0; i < _pollfds.size(); )
		{
			if (_pollfds[i].revents & POLLIN)
			{
				if (_pollfds[i].fd == _server_Socket_fd)
				{
					acceptNewClient();
					i++;
				}
				else
				{
					int client_fd = _pollfds[i].fd;
					handleClientMessage(client_fd);
					i++;
				}
			}
			else if (_pollfds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
			{
				if (_pollfds[i].fd == _server_Socket_fd)
				{
					std::cerr << "Fatal error on server socket!" << std::endl;
					_running = false;
					break;
				}
				else
				{
					int client_fd = _pollfds[i].fd;
					std::cout << "Client " << client_fd << " disconnected (error/hup)." << std::endl;
					leaveAllChannels(*this, &_clients.at(client_fd));
					markClientForRemove(client_fd);
					i++;
				}
			}
			else
			{
				i++;
			}
		}
		cleanupClients();
	}
}

Channel *Server::getChannel(std::string &name) {
	if (this->_channels.find(name) != this->_channels.end())
		return this->_channels[name];
	return NULL;
}

Channel *Server::createChannel(std::string name, std::string key, Client *creator) {
	Channel *newChannel = new Channel(name, creator);

	if (!key.empty())
	{
		newChannel->setPassword(key);
		newChannel->setKeyRequired(true);
	}
	_channels[name] = newChannel;
	return newChannel;
}

void	Server::removeChannel(const std::string &name) {
	std::map<std::string, Channel*>::iterator it = _channels.find(name);
	if (it != _channels.end()) {
		delete it->second;
		_channels.erase(it);
	}
}

std::vector<std::string> Server::splitString(const std::string &s, char d) {
	std::vector<std::string> tokens;
	std::stringstream ss(s);
	std::string token;
	while (std::getline(ss, token, d)) {
		if (!token.empty())
			tokens.push_back(token);
	}
	return tokens;
}

Client *Server::getClient(std::string &name) {
	for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
		if (it->second.getNickname() == name)
			return &(it->second);
	}
	return NULL;
}

void Server::markClientForRemove(int fd) {
	for (size_t x = 0; x < this->_clientsToRemove.size(); ++x) {
		if (this->_clientsToRemove[x] == fd)
			return; 
	}
	this->_clientsToRemove.push_back(fd);
}

void Server::cleanupClients() {
	for (size_t x = 0; x < this->_clientsToRemove.size(); ++x) {
		removeClient(this->_clientsToRemove[x]);
	}
	this->_clientsToRemove.clear();
}