/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 14:32:56 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 11:54:33 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

// Commande PASS : vérifie l'accès au server par le mot de passe du serveur
void Server::cmdPass(Client *client, const std::vector<std::string> &args, const std::string &rawCommand)
{
    (void)rawCommand; // Unused parameter
    
    // Error 461
    if (args.size() < 2)
    {
        std::cout << RED "PASS command error: need more params" << RESET << std::endl;
        ERR_NEEDMOREPARAMS(client, args[0]);
        return ;
    }

    // Error 462
    if (client->isRegistered())
    {
        std::cout << RED "PASS command error: client already registered" << RESET << std::endl;
        ERR_ALREADYREGISTERED(client);
        return ;
    }

    // Error 464
    if (args[1] != this->_password)
    {
        std::cout << RED "PASS command error: password mismatch" << RESET << std::endl;
        ERR_PASSWDMISMATCH(client);
        this->removeClient(client->getFd());
    }
    else
    {
        client->setPasswordOk(true);
        // Try to complete registration if all conditions are met
        if (client->tryRegister())
            sendWelcomeMessages(client);
    }
}