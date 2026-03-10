#include "../include/Bot_bonus.hpp"

int main(int argc, char** argv) {
	if (argc != 5) {
		std::cerr << "Usage: ./ircbot <ip> <port> <password> \"<channel1>,<channel2>,...\"" << std::endl;
		return 1;
	}

	std::string ip = argv[1];
	std::stringstream portStream(argv[2]);
	unsigned short port;
	if (!(portStream >> port) || !portStream.eof()) {
		std::cerr << "Error: Invalid port number." << std::endl;
		return 1;
	}
	std::string	password = argv[3];
	std::string	channel = argv[4];

	if (channel.empty() || channel[0] != '#') {
		std::cerr << "Error: Channel name must start with '#'" << std::endl;
		return 1;
	}

	Bot bot(ip, port, password);

    std::stringstream ss(channel);
    std::string item;
    while (std::getline(ss, item, ',')) {
        if (!item.empty() && item[0] == '#') {
            bot.addChannel(item);
        } else if (!item.empty()) {
            std::cerr << "Warning: Skipping invalid channel '" << item << "' (must start with '#')" << std::endl;
        }
    }

    bot.addBadWord("fuck");
    bot.addBadWord("shit");
    bot.addBadWord("kill");

	try {
		bot.connect();
		bot.run();
	} catch (std::exception& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}
