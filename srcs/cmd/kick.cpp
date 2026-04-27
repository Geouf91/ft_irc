/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:40:14 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:32:11 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande KICK : expulse un ou plusieurs clients d'un channel
void Server::cmdKick(Client *client, const std::vector<std::string> &args, const std::string &cmd)
{
    // Error 461
    if (args.size() < 3)
    {
        std::cout << RED "KICK command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }

    Channel *channel = this->getChannel(args[1]);

    // Error 403
    if (!channel)
    {
        std::cout << RED "KICK command error: no such channel '" << args[1] << "'" << RESET << std::endl;
        ERR_NOSUCHCHANNEL(client, args[1]);
        return;
    }

    // Error 442
    if (!channel->hasMember(client))
    {
        std::cout << RED "KICK command error: client not on channel '" << channel->getName() << "'" << RESET << std::endl;
        ERR_NOTONCHANNEL(client, channel);
        return;
    }

    // Error 482 - Must be channel operator to kick
    if (!channel->isOperator(client))
    {
        std::cout << RED "KICK command error: client is not channel operator for '" << channel->getName() << "'" << RESET << std::endl;
        ERR_CHANOPRIVSNEEDED(client, channel);
        return;
    }

    // extract clients to kick
    std::vector<std::string> clientsToKick;
    parseArgOnCommas(clientsToKick, args[2]);

    for (size_t i = 0; i < clientsToKick.size(); i++)
    {
        Client *targetClient = NULL;
        for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
        {
            if (it->second->getNickname() == clientsToKick[i])
            {
                targetClient = it->second;
                break;
            }
        }
        // Error 401
        if (!targetClient)
        {
            std::cout << RED "KICK command error: no such nick '" << clientsToKick[i] << "'" << RESET << std::endl;
            ERR_NOSUCHNICK(client, clientsToKick[i]);
            continue;
        }

        // Error 441
        if (!channel->hasMember(targetClient))
        {
            std::cout << RED "KICK command error: target client '" << clientsToKick[i] << "' not in channel '" << channel->getName() << "'" << RESET << std::endl;
            ERR_USERNOTINCHANNEL(client, channel);
            continue;
        }
        
        // Prevent self-harm
        if (targetClient == client)
        {
            std::cout << RED "KICK command error: client cannot kick themselves '" << clientsToKick[i] << "'" << RESET << std::endl;
            continue;
        }

        // extract reason
        std::string reason = "Kicked";
        if (args.size() > 3)
        {
            size_t pos = cmd.find(':');
            if (pos != std::string::npos && pos + 1 < cmd.length())
                reason = cmd.substr(pos + 1);
        }

        // broadcast kick message
        std::string kickArgs = channel->getName() + " " + targetClient->getNickname() + " :" + reason;
        channel->broadcastAction(client, "KICK", kickArgs);
        
        std::string logMessage = client->getNickname() + " kicked " + targetClient->getNickname() + " from channel '" + channel->getName() + "' Reason: " + reason;
        std::cout << GREEN << logMessage << RESET << std::endl;

        // remove target client from channel
        channel->removeMember(targetClient);
        if (channel->isInviteOnly() && channel->isInvited(targetClient))
        {
            channel->uninviteClient(targetClient);
        }
    }
}
