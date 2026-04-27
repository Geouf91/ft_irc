/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   privmsg.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:35:50 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:17:35 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande PRIVMSG : envoie un message privé à un utilisateur ou un channel
void Server::cmdPrivmsg(Client *client, const std::vector<std::string> &args, const std::string &cmd)
{
    // Error 451
    if (!client->isRegistered())
    {
        std::cout << RED "PRIVMSG command error: client not registered" << RESET << std::endl;
        ERR_NOTREGISTERED(client);
        return;
    }

    // Error 411
    if (args.size() < 2)
    {
        std::cout << RED "PRIVMSG command error: no recipient given" << RESET << std::endl;
        ERR_NORECIPIENT(client, args[0]);
        return;
    }

    size_t pos = cmd.find(':');
    if (pos == std::string::npos || pos + 1 >= cmd.length())
    {
        std::cout << RED "PRIVMSG command error: no text to send" << RESET << std::endl;
        ERR_NOTEXTTOSEND(client);
        return;
    }
    std::string message = cmd.substr(pos + 1);

    std::string target = args[1];
    std::string fullMessage = ":" + client->getNickname() + "!" + client->getUsername() + "@localhost PRIVMSG " + target + " :" + message + "\r\n";
    // std::cout << BLUE "Message sent: " << fullMessage << RESET;

    if (target[0] == '#')
    {
        Channel *channel = this->getChannel(target);
        // Error 403
        if (!channel)
        {
            std::cout << RED "PRIVMSG command error: no such channel '" << target << "'" << RESET << std::endl;
            ERR_NOSUCHCHANNEL(client, target);
            return;
        }
        if (!channel->hasMember(client))
        {
            std::cout << RED "PRIVMSG command error: client is not a member of channel '" << target << "'" << RESET << std::endl;
            ERR_CANNOTSENDTOCHAN(client, channel);
            return;
        }
        std::cout << GREEN "[" << client->getNickname() << "] sent message to channel [" << channel->getName() << "] :" + message << RESET << std::endl;
        channel->broadcast(fullMessage, client);
    }
    else
    {
        Client *targetClient = NULL;
        for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
        {
            if (it->second->getNickname() == target)
            {
                targetClient = it->second;
                break;
            }
        }
        // Error 401
        if (!targetClient)
        {
            std::cout << RED "PRIVMSG command error: no such nick '" << target << "'" << RESET << std::endl;
            ERR_NOSUCHNICK(client, target);
            return;
        }
        targetClient->sendMessage(fullMessage);
        std::cout << GREEN "[" << client->getNickname() << "] sent private message to [" << targetClient->getNickname() << "]" << RESET << std::endl;
    }
}