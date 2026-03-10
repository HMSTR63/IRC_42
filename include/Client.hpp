#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>

class Client {
    private:
		int			_fd;
		std::string	_nickname;
		std::string	_username;
		std::string	_hostname;
		std::string	_realname;
		std::string	_buffer;
		bool		_isRegistered;
		bool		_hasGivenPassword;
		std::vector<std::string>	_joinedChannels;

    public:
		Client(int fd);
		~Client();

		int		getFd() const;
		void	setNickname(std::string const &nickname);
		void	setUsername(std::string const &username);
		void	setHostname(std::string const &hostname);
		void	setRealname(std::string const &realname);
		void	setHasGivenPassword(bool hasGivenPassword);
		void	setIsRegistered(bool isRegistered);

		std::string	getNickname() const;
		std::string	getUsername() const;
		std::string	getHostname() const;
		std::string	getRealname() const;
		std::vector<std::string>	getChannels() const;
		bool		hasGivenPassword() const;
		bool		isRegistered() const;

		std::string	&getBuffer();
		void		addToBuffer(std::string const &str);
		void		clearBuffer();

		void	addChannel(std::string const &channelName);
		void	removeChannel(std::string const &channelName);

		void	reply(const std::string &msg);
};

#endif