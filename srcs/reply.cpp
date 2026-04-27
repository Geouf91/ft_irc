/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reply.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gburtin <gburtin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 19:17:58 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/09 17:06:24 by gburtin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "reply.hpp"
#include <sstream>

// default
void sendNumeric(Client *client, int code, const std::string &message)
{
    std::string nick = client->getNickname();
    if (nick.empty())
        nick = "*";
    
    std::ostringstream oss;
    oss << code;
    std::string response = ":localhost " + oss.str() + " " + nick + " " + message + "\r\n";
    client->sendMessage(response);
}

// Reply 001
void RPL_WELCOME(Client *client)
{
    std::string nick = client->getNickname();
    std::string message = ":localhost 001 " + nick + " :Welcome to the Internet Relay Network " + nick + "!" + client->getUsername() + "@localhost\r\n";
    client->sendMessage(message);
}

// Reply 002
void RPL_YOURHOST(Client *client)
{
    std::string nick = client->getNickname();
    std::string message = ":localhost 002 " + nick + " :Your host is localhost, running version 1.0\r\n";
    client->sendMessage(message);
}

// Reply 003
void RPL_CREATED(Client *client)
{
    std::string nick = client->getNickname();
    std::string message = ":localhost 003 " + nick + " :This server was created today\r\n";
    client->sendMessage(message);
}

// Reply 004
void RPL_MYINFO(Client *client)
{
    std::string nick = client->getNickname();
    std::string message = ":localhost 004 " + nick + " localhost 1.0 o itkol\r\n";
    client->sendMessage(message);
}

// Reply 221
void RPL_UMODEIS(Client *client, const std::string &modes)
{
    std::string message = ":localhost 221 " + client->getNickname() + " " + modes + "\r\n";
    client->sendMessage(message);
}

/*
MODE - Change the channel’s mode:
    · i: Set/remove Invite-only channel
    · t: Set/remove the restrictions of the TOPIC command to channel operators
    · k: Set/remove the channel key (password)
    · o: Give/take channel operator privilege
    · l: Set/remove the user limit to channel
*/

// Reply 324
void RPL_CHANNELMODEIS(Client *client, Channel *channel)
{
    std::string modes = "+";
    if (channel->isInviteOnly())
        modes += "i";
    if (channel->isTopicRestricted())
        modes += "t";
    if (channel->isPasswordProtected())
        modes += "k";
    
    
    std::string message = ":localhost 324 " + client->getNickname() + " " + channel->getName() + " " + modes + "\r\n";
    client->sendMessage(message);
}

// Reply 329
void RPL_CREATIONTIME(Client *client, Channel *channel)
{
    std::stringstream ss;
    ss << channel->getCreationTime();
    std::string time = ss.str();
    std::string message = ":localhost 329 " + client->getNickname() + " " + channel->getName() + " " + time + "\r\n";
    client->sendMessage(message);
}

// Reply 331
void RPL_NOTOPIC(Client *client, Channel *channel)
{
    std::string message = ":localhost 331 " + client->getNickname() + " " + channel->getName() + " :No topic is set\r\n";
    client->sendMessage(message);
}

// Reply 332
void RPL_TOPIC(Client *client, Channel *channel)
{
    std::string message = ":localhost 332 " + client->getNickname() + " " + channel->getName() + " :" + channel->getTopic() + "\r\n";
    client->sendMessage(message);
}

// Reply 341
void RPL_INVITING(Client *client, Channel *channel, Client *invitedClient)
{
    std::string message = ":localhost 341 " + client->getNickname() + " " + invitedClient->getNickname() + " " + channel->getName() + "\r\n";
    client->sendMessage(message);
}

// Reply 353
void RPL_NAMREPLY(Client *client, Channel *channel)
{
        std::string memberList;
        const std::set<Client*> members = channel->getMembers();
        for (std::set<Client*>::iterator it = members.begin(); it != members.end(); ++it)
        {
            if (!memberList.empty())
                memberList += " ";
            // Prefix operators with @
            if (channel->isOperator(*it))
                memberList += "@";
            memberList += (*it)->getNickname();
        }
        std::string reply = ":localhost 353 " + client->getNickname() + " = " + channel->getName() + " :" + memberList + "\r\n";
        client->sendMessage(reply);
}

// Reply 366
void RPL_ENDOFNAMES(Client *client, Channel *channel)
{
    std::string message = ":localhost 366 " + client->getNickname() + " " + channel->getName() + " :End of /NAMES list\r\n";
    client->sendMessage(message);
}