/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mode.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:44:43 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:54:58 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

/*
MODE - Change the channel’s mode:
    · i: Set/remove Invite-only channel
    · t: Set/remove the restrictions of the TOPIC command to channel operators
    · k: Set/remove the channel key (password)
    · o: Give/take channel operator privilege
    · l: Set/remove the user limit to channel
*/

/* ******************************************************************************** */
// Commande MODE : permet de voir ou de changer les modes d'un channel
// MODE <target> {[+|-]<mode> [<mode params>]}

void Server::iMode(Channel *channel, bool adding)
{
	channel->setInviteOnly(adding);
}

void Server::tMode(Channel *channel, bool adding)
{
	channel->setTopicRestricted(adding);
}

void Server::kMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args)
{
	if (adding)
	{
		// Error 461 - Need more params
		if (paramIndex >= args.size())
		{
			std::cout << RED "MODE -k command error: need more params for key" << RESET << std::endl;
			ERR_NEEDMOREPARAMS(client, args[0]);
			return;
		}
		channel->setPassword(args[paramIndex]);
		channel->setPasswordProtected(true);
		paramIndex++;
	}
	else
	{
		channel->setPasswordProtected(false);
		channel->setPassword("");
	}
}

void Server::oMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args)
{
	// Error 461 - Need more params
	if (paramIndex >= args.size())
	{
		std::cout << RED "MODE -o command error: need more params for operator" << RESET << std::endl;
		ERR_NEEDMOREPARAMS(client, args[0]);
		return;
	}
	Client *targetClient = NULL;
	for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
	{
		if (it->second->getNickname() == args[paramIndex])
		{
			targetClient = it->second;
			break;
		}
	}
	// Error 401 - No such nick
	if (!targetClient)
	{
		std::cout << RED "MODE -o command error: no such nick '" << args[paramIndex] << "'" << RESET << std::endl;
		ERR_NOSUCHNICK(client, args[paramIndex]);
		return;
	}
	if (adding)
		channel->addOperator(targetClient);
	else
	{
		if (channel->getOperators().size() <= 1 && channel->isOperator(targetClient))
		{
			std::cout << RED "MODE -o command error: cannot remove the only operator from channel '" << channel->getName() << "'" << RESET << std::endl;
			return;
		}
		channel->removeOperator(targetClient);
	}
	paramIndex++;
}

void Server::lMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args)
{
	if (adding)
	{
		if (paramIndex >= args.size())
		{
			std::cout << RED "MODE -l command error: need more params for limit" << RESET << std::endl;
			ERR_NEEDMOREPARAMS(client, args[0]);
			return;
		}
		size_t limit = static_cast<size_t>(std::atoi(args[paramIndex].c_str()));
		channel->setMaxMembers(limit);
		paramIndex++;
	}
	else
		channel->setMaxMembers(0);
}

void Server::processModeChanges(Client *client, Channel *channel, const std::string &modeChanges, const std::vector<std::string> &args)
{
	bool adding = true;
	size_t paramIndex = 3;
	for (size_t i = 0; i < modeChanges.length(); ++i)
	{
		char modeChar = modeChanges[i];
		if (modeChar == '+')
			adding = true;
		else if (modeChar == '-')
			adding = false;
		else
		{
			switch (modeChar)
			{
				case 'i': // Invite-only
					iMode(channel, adding);
					break;
				case 't': // Topic restricted
					tMode(channel, adding);
					break;
				case 'k': // Key (password)
					kMode(client, channel, adding, paramIndex, args);
					break;
				case 'o': // Operator privilege
					oMode(client, channel, adding, paramIndex, args);
					break;
				case 'l': // User limit (number)
					lMode(client, channel, adding, paramIndex, args);
					break;
				default:
					std::cout << RED "MODE command error: unknown mode character '" << modeChar << "'" << RESET << std::endl;
					break;
			}
		}
	}
}

void Server::cmdMode(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Error 461 - Need more params
    if (args.size() < 2)
    {
        std::cout << RED "MODE command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }

	// Ignore user MODE when connecting with irssi for now
	if (args[1] == client->getNickname())
	{
		// std::cout << BLUE "User MODE command ignored '" << client->getNickname() << "'" << RESET << std::endl;
		return;
	}

	// Error 476 - Bad channel mask
	if (!isValidChannelName(args[1]))
	{
		std::cout << RED "MODE command error: Invalid channel name: " << args[1] << RESET << std::endl;
		ERR_BADCHANMASK(client, args[1]);
		return;
	}

    Channel *channel = this->getChannel(args[1]);

    // Error 403 - No such channel
    if (!channel)
    {
        std::cout << RED "MODE command error: no such channel '" << args[1] << "'" << RESET << std::endl;
        ERR_NOSUCHCHANNEL(client, args[1]);
        return;
    }

    // Error 442 - Client not on channel
    if (!channel->hasMember(client))
    {
        std::cout << RED "MODE command error: client not on channel '" << channel->getName() << "'" << RESET << std::endl;
        ERR_NOTONCHANNEL(client, channel);
        return;
    }

	// RPL 329 && 324 - Return current modes if no modestring provided
    if (args.size() == 2)
    {
		// std::cout << BLUE "Returning current MODE for channel '" << channel->getName() << "'" << RESET << std::endl;
        RPL_CHANNELMODEIS(client, channel);
		RPL_CREATIONTIME(client, channel);
        return;
    }

    // Error 482 - Must be channel operator to change modes
    if (!channel->isOperator(client))
    {
        std::cout << RED "MODE command error: client is not channel operator for '" << channel->getName() << "'" << RESET << std::endl;
        ERR_CHANOPRIVSNEEDED(client, channel);
        return;
    }

	// Process mode changes
	std::string modeChanges = args[2];
	processModeChanges(client, channel, modeChanges, args);

	// After processing, send updated modes to client
	RPL_CHANNELMODEIS(client, channel);
	std::cout << GREEN "MODE command processed successfully for channel '" << channel->getName() << "'" << RESET << std::endl;
}
