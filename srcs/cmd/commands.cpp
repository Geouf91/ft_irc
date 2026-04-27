/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 14:38:54 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/14 13:07:01 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "Bot.hpp"

// Parse et exécute une commande IRC reçue d'un client
void Server::processCommand(int fd, const std::string &command)
{
	if (_clients.find(fd) == _clients.end())
		return;

	Client *client = _clients[fd];
	std::vector<std::string> args = splitCommand(command, ' ');
	if (args.empty())
		return;

	std::string cmd = toUpperCase(args[0]);
	args[0] = cmd;
	std::map<std::string, CommandHelp>::iterator it = _commandHandlers.find(cmd);
	
	if (it != _commandHandlers.end())
	{
		if (!client->isRegistered() && 
		    cmd != "PASS" && cmd != "NICK" && cmd != "USER" && 
		    cmd != "CAP" && cmd != "PING" && cmd != "PONG")
		{
			ERR_NOTREGISTERED(client);
			return;
		}

		CommandHelp handler = it->second;
		(this->*handler)(client, args, command);
		
		if (cmd == "PASS" && _clients.find(fd) == _clients.end())
			return;
	}
	else
	{
		ERR_UNKNOWNCOMMAND(client, cmd);
	}
}

// Initialize the command handlers map
void Server::initCommandHelp()
{
	_commandHandlers["CAP"] = &Server::cmdCap;
	_commandHandlers["PING"] = &Server::cmdPing;
	_commandHandlers["PONG"] = &Server::cmdPong;
	_commandHandlers["PASS"] = &Server::cmdPass;
	_commandHandlers["NICK"] = &Server::cmdNick;
	_commandHandlers["USER"] = &Server::cmdUser;
	_commandHandlers["JOIN"] = &Server::cmdJoin;
	_commandHandlers["PRIVMSG"] = &Server::cmdPrivmsg;
	_commandHandlers["TOPIC"] = &Server::cmdTopic;
	_commandHandlers["MODE"] = &Server::cmdMode;
	_commandHandlers["KICK"] = &Server::cmdKick;
	_commandHandlers["INVITE"] = &Server::cmdInvite;
}

