/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:35:22 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:54:48 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande JOIN : permet à un client de rejoindre un channel (créé s'il n'existe pas)
void Server::cmdJoin(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // std::cout << BLUE "Processing JOIN command from client [fd:" << client->getFd() << "]" << RESET << std::endl;
    
    // Error 451
    if (!client->isRegistered())
    {
        std::cout << RED "JOIN command error: client not registered" << RESET << std::endl;
        ERR_NOTREGISTERED(client);
        return;
    }
    
    //  Error 461
    if (args.size() < 2)
    {
        std::cout << RED "JOIN command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }

    // parse args
    std::vector<std::string> channelNames;
    parseArgOnCommas(channelNames, args[1]);
    std::vector<std::string> channelKeys;
    if (args.size() == 3) 
        parseArgOnCommas(channelKeys, args[2]);
    if (channelNames.empty())
        return;
    
    // // print channel names and keys
    // for (size_t i = 0; i < channelNames.size(); ++i)
    // {
    //     std::cout << "Channel to join: " << channelNames[i];
    //     if (i < channelKeys.size())
    //         std::cout << " with key: " << channelKeys[i];
    //     std::cout << std::endl;
    // }

    for (size_t i = 0; i < channelNames.size(); ++i)
    {
        //  Error 476
        if (!isValidChannelName(channelNames[i]))
        {
            std::cout << RED "JOIN command error: Invalid channel name: " << channelNames[i] << RESET << std::endl;
            ERR_BADCHANMASK(client, channelNames[i]);
            continue;
        }

        Channel *channel = this->getChannel(channelNames[i]);

        // Create channel if it doesn't exist
        if (!channel)
        {
            channel = this->createChannel(channelNames[i]);
            std::cout << GREEN "Channel created: " << channelNames[i] << RESET << std::endl;
        }
        
        // Make first real user an operator
        if (channel->memberCount() == 0)
        {
            channel->addOperator(client);
        }

        // Error 475
        if (channel->isPasswordProtected())
        {
            std::string providedKey = (i < channelKeys.size()) ? channelKeys[i] : "";
            if (providedKey != channel->getPassword())
            {
                std::cout << RED "JOIN command error: Incorrect key for channel: " << channelNames[i] << RESET << std::endl;
                ERR_BADCHANNELKEY(client, channel);
                return;
            }
        }

        // Error 471 
        if (channel->getMaxMembers() > 0 && channel->memberCount() >= channel->getMaxMembers())
        {
            std::cout << RED "JOIN command error: Channel is full: " << channelNames[i] << RESET << std::endl;
            ERR_CHANNELISFULL(client, channel);
            return;
        }

        // Error 473
        if (channel->isInviteOnly())
        {
            if (channel->getInvited().find(client) == channel->getInvited().end())
            {
                std::cout << RED "JOIN command error: " << client->getNickname() << " is not invited to channel '" << channelNames[i] << "'" << RESET << std::endl;
                ERR_INVITEONLYCHAN(client, channel);
                return;
            }
        }

        // add member to channel
        channel->addMember(client);

        // JOIN message to channel members
        channel->broadcastAction(client, args[0], channelNames[i]);

        // Reply 332 or 331
        if (channel->getTopic().empty())
            RPL_NOTOPIC(client, channel);
        else
            RPL_TOPIC(client, channel);

        // Reply 353
        RPL_NAMREPLY(client, channel);
        // Reply 366
        RPL_ENDOFNAMES(client, channel);
        std::cout << GREEN << client->getNickname() << " joined channel '" << channelNames[i] << "'" << RESET << std::endl;
    }
}
