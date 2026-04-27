/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   topic.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:39:45 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:04:47 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande TOPIC : permet de voir ou de changer le topic d'un channel
void Server::cmdTopic(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Error 461
    if (args.size() < 2)
    {
        std::cout << RED "TOPIC command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }
    
    Channel *channel = this->getChannel(args[1]);

    // Error 403
    if (!channel)
    {
        std::cout << RED "TOPIC command error: no such channel '" << args[1] << "'" << RESET << std::endl;
        ERR_NOSUCHCHANNEL(client, args[1]);
        return;
    }

    // Error 442
    if (!channel->hasMember(client))
    {
        std::cout << RED "TOPIC command error: client is not on channel '" << channel->getName() << "'" << RESET << std::endl;
        ERR_NOTONCHANNEL(client, channel);
        return;
    }

    // if only channel as argument, return topic
    if (args.size() == 2)
    {
        // Reply 332 or 331
        if (channel->getTopic().empty())
            RPL_NOTOPIC(client, channel);
        else
            RPL_TOPIC(client, channel);
        return;
    }

    if (channel->isTopicRestricted() && !channel->isOperator(client))
    {
        std::cout << RED "TOPIC command error: client is not channel operator for '" << channel->getName() << "'" << RESET << std::endl;
        ERR_CHANOPRIVSNEEDED(client, channel);
        return;
    }
    
    // get topic from rawCommand (after the colon)
    size_t pos = rawCommand.find(':');
    if (pos == std::string::npos)
    {
        std::cout << RED "TOPIC command error: no text to send" << RESET << std::endl;
        ERR_NOTEXTTOSEND(client);
        return;
    }
    
    std::string message = rawCommand.substr(pos + 1);
    
    // reset topic to null if empty ("TOPIC #channel :")
    if (message.empty())
    {
        channel->setTopic("");
        return;
    }
    
    channel->setTopic(message);
    channel->broadcastAction(client, args[0], args[1] + " :" + message);
    std::cout << GREEN "Topic set for channel '" << channel->getName() << "' to: '" << message << "'" << RESET << std::endl;

}