#include "Server.hpp"

// Commande PONG : reçoit la réponse du client au PING
void Server::cmdPong(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
	(void)args;       
	(void)rawCommand;
	
	client->setLastPingSent(0);
}
