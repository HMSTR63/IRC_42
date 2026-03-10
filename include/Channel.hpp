#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <iostream>
# include <string>
# include <map>
# include <vector>
# include <set>
# include <ctime>

class Client;

class Channel {
    private:
		std::string	_name;
		std::string	_topic;
		std::string	_topicSetter;
		std::string	_password;
		time_t		_topicTime;

        // Modes
		bool	_inviteOnly;
		bool	_topicRestricted;
		bool	_keyRequired;
		bool	_limitRequired;
		size_t	_userLimit;

        // Containers
		std::map<int, Client*> _members;
		std::set<Client*> _operators;
		std::set<Client*> _invited;

		Channel(const Channel &other);
		Channel &operator=(const Channel &other);

    public:
		Channel();
		Channel(const std::string& name, Client* creator);
		~Channel();

        // Getters
		std::string	getName() const;
		std::string	getClientList() const;
		std::string	getTopic() const;
		std::string	getPassword() const;
		size_t		getMemberSize() const;
		size_t		getUserLimit() const;
		bool		isFull() const;
		bool		isEmpty() const;
        
        // Mode getters
		bool	isInviteOnly() const;
		bool	isTopicRestricted() const;
		bool	isKeyRequired() const;
		bool	isLimitRequired() const;

        // Setters
		void	setName(const std::string& name);
		void	setTopic(const std::string& topic, const std::string& setterName);
		void	setPassword(const std::string& password);
		void	setUserLimit(size_t limit);

        // Mode Toggles (for binary modes: +i, +t, etc.)
		void	setInviteOnly(bool state);
		void	setTopicRestricted(bool state);
		void	setKeyRequired(bool state);
		void	setLimitRequired(bool state);

        // Member Management
		void	addMember(Client* c);
		bool	isMember(Client* c) const;
		void	removeMember(Client* c);
        
        // Operator Management
		bool	isOperator(Client* c) const;
		void	addOperator(Client* c);
		void	removeOperator(Client* c);

        // Invite Management
		void	inviteUser(Client* c);
		bool	isInvited(Client* c) const;
		void	removeInvite(Client* c);

        // Broadcasting
		void	broadcast(const std::string& message);
		void	broadcastExcept(const std::string& message, Client* sender);
};

#endif