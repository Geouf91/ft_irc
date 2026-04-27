#include "Server.hpp"

// Commande CAP : gère la négociation des capacités IRC
void Server::cmdCap(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
	(void)rawCommand; 
	
	if (args.size() > 1 && args[1] == "LS")
	{
		client->setCapNegotiating(true);
		client->sendMessage(":server CAP * LS :\r\n");
	}
	else if (args.size() > 1 && args[1] == "END")
	{
		client->setCapNegotiating(false);
		if (client->tryRegister())
			sendWelcomeMessages(client);
	}
}
