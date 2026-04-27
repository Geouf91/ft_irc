/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   user.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:34:00 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/13 16:20:35 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande USER : définit le username du client (ne peut pas être changé après enregistrement)
// <username> <mode> <hostname(ignore)> :<realname>
void Server::cmdUser(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Check if password was given first
    if (!client->isPasswordOk())
    {
        std::cout << RED "USER command error: password required first" << RESET << std::endl;
        ERR_NOTREGISTERED(client);
        return;
    }
    
    // Error 461
    if (args.size() < 5)
    {
        std::cout << RED "USER command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return;
    }
    // Error 462
    if (client->isRegistered())
    {
        std::cout << RED "USER command error: client already registered" << RESET << std::endl;
        ERR_ALREADYREGISTERED(client);
        return;
    }

    std::string username = extractUsername(args[1]);
    std::string realname = extractRealname(args);

    client->setUsername(username);
    client->setRealname(realname);
    
    // Try to complete registration if all conditions are met
    if (client->tryRegister())
        sendWelcomeMessages(client);
}
