/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:33:32 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/14 12:06:34 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande NICK : définit ou change le nickname du client (doit être unique)
void Server::cmdNick(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Check if password was given first (if not registered yet)
    if (!client->isRegistered() && !client->isPasswordOk())
    {
        std::cout << RED "NICK command error: password required first" << RESET << std::endl;
        ERR_NOTREGISTERED(client);
        return;
    }
    
    // Error 431: No nickname given
    if (args.size() < 2)
    {
        std::cout << RED "NICK command error: no nickname given" << RESET << std::endl;
        ERR_NONICKNAMEGIVEN(client);
        return;
    }

    std::string nick = args[1];
    
    // Error 432: Erroneous nickname
    if (!isValidNickname(nick))
    {
        std::cout << RED "NICK command error: erroneous nickname '" << nick << "'" << RESET << std::endl;
        ERR_ERRONEUSNICKNAME(client, nick);
        return;
    }
    
    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        // Error 433: Nickname in use
        if (it->second != client && it->second->getNickname() == nick)
        {
            std::cout << RED "NICK command error: nickname '" << nick << "' is already in use" << RESET << std::endl;
            ERR_NICKNAMEINUSE(client, nick);
            return;
        }
    }

    std::string oldNick = client->getNickname();
    client->setNickname(nick);
    
    if (client->isRegistered() && !oldNick.empty())
    {
        std::string notification = ":" + oldNick + "!" + client->getUsername() + "@localhost NICK :" + nick + "\r\n";
        client->sendMessage(notification);
    }
    else
    {
        // Try to complete registration if all conditions are met
        if (client->tryRegister())
            sendWelcomeMessages(client);
    }
    std::cout << GREEN "Client fd " << client->getFd() << " set nickname to '" << nick << "'" << RESET << std::endl;
}