#include "Server.hpp"

// Commande PING : répond avec PONG pour maintenir la connexion
void Server::cmdPing(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
	(void)rawCommand; 
	
	std::string token = (args.size() > 1) ? args[1] : "";
	std::string pongMsg = ":server PONG server :" + token + "\r\n";
	client->sendMessage(pongMsg);
}
