/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   invite.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:40:50 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:17:15 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande INVITE : invite un client à rejoindre un channel
// INVITE <nickname> <channel>
void Server::cmdInvite(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Error 461
    if (args.size() < 3)
    {
        std::cout << RED "INVITE command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }

    Channel *channel = this->getChannel(args[2]);

    // Error 403
    if (!channel)
    {
        std::cout << RED "INVITE command error: no such channel '" << args[2] << "'" << RESET << std::endl;
        ERR_NOSUCHCHANNEL(client, args[2]);
        return;
    }

    // Error 442
    if (!channel->hasMember(client))
    {
        std::cout << RED "INVITE command error: client not on channel '" << channel->getName() << "'" << RESET << std::endl;
        ERR_NOTONCHANNEL(client, channel);
        return;
    }

    // Error 482 - Must be channel operator to invite if channel is invite-only
    if (channel->isInviteOnly() && !channel->isOperator(client))
    {
        std::cout << RED "INVITE command error: privileges are not sufficient for '" << channel->getName() << "'" << RESET << std::endl;
        ERR_CHANOPRIVSNEEDED(client, channel);
        return;
    }

    Client *targetClient = NULL;
    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        if (it->second->getNickname() == args[1])
        {
            targetClient = it->second;
            break;
        }
    }

    // Error 401
    if (!targetClient)
    {
        std::cout << RED "INVITE command error: no such nick '" << args[1] << "'" << RESET << std::endl;
        ERR_NOSUCHNICK(client, args[1]);
        return;
    }

    // Error 443
    if (channel->hasMember(targetClient))
    {
        std::cout << RED "INVITE command error: target client '" << args[1] << "' already on channel '" << channel->getName() << "'" << RESET << std::endl;
        ERR_USERONCHANNEL(client, channel);
        return;
    }
    
    channel->inviteClient(targetClient);
    RPL_INVITING(client, channel, targetClient);
    
    // Send INVITE message to target user
    std::string inviteMsg = ":" + client->getNickname() + "!" + client->getUsername() + "@localhost INVITE " + targetClient->getNickname() + " " + channel->getName() + "\r\n";
    targetClient->sendMessage(inviteMsg);
    
    std::cout << GREEN << client->getNickname() << " invited " << targetClient->getNickname() << " to " << channel->getName() << RESET << std::endl;
}
