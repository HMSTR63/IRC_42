#include "include/Server.hpp"
#include <cstdlib>
#include <sstream>
#include <unistd.h>


int main(int argc, char **argv)
{

    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
        return 1;
    }

    std::stringstream ss(argv[1]);
    unsigned short port;

    if (!(ss >> port) || !ss.eof())
    {
        std::cerr << "Error: Invalid port number." << std::endl;
        return 1;
    }

    std::string password = argv[2];
    std::cout << "Server starting on port " << port << " with password " << password << std::endl;

    try
    {
		Server server(port, password);
		server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
	// std::cout << "\n=== Final FD Check (lsof) ===\n";
    // system("lsof -c ircserv");
	// std::cout << "\n=== Final Memory Check ===\n";
	// system("leaks ircserv");
    return 0;
}