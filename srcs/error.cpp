/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 19:01:42 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:16:44 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "error.hpp"

// ERROR message
// void errorMessage(int clientFd, const std::string &reason)
// {
//     std::string response = "ERROR :" + reason + ")\r\n";
//     send(clientFd, response.c_str(), response.length(), 0);
// }

// Error 401
void ERR_NOSUCHNICK(Client *client, std::string nick)
{
	std::string message = ":localhost 401 "  + client->getNickname() + " "+ nick + " :No such nick/channel\r\n";
	client->sendMessage(message);
}

// Error 403
void ERR_NOSUCHCHANNEL(Client *client, const std::string &channelName)
{
	std::string message = ":localhost 403 " + client->getNickname() + " " + channelName + " :No such channel\r\n";
	client->sendMessage(message);
}

// Error 404
void ERR_CANNOTSENDTOCHAN(Client *client, Channel *channel)
{
	std::string message = ":localhost 404 " + client->getNickname() + " " + channel->getName() + " :Cannot send to channel\r\n";
	client->sendMessage(message);
}

// Error 411
void ERR_NORECIPIENT(Client *client, const std::string &command)
{
	std::string message = ":localhost 411 " + client->getNickname() + " " + command + " :No recipient given\r\n";
	client->sendMessage(message);
}

// Error 412
void ERR_NOTEXTTOSEND(Client *client)
{
	std::string message = ":localhost 412 " + client->getNickname() + " :No text to send\r\n";
	client->sendMessage(message);
}

// Error 421
void ERR_UNKNOWNCOMMAND(Client *client, const std::string &command)
{
	std::string message = ":localhost 421 " + client->getNickname() + " " + command + " :Unknown command\r\n";
	client->sendMessage(message);
}

// Error 431
void ERR_NONICKNAMEGIVEN(Client *client)
{
	std::string message = ":localhost 431 " + client->getNickname() + " :No nickname given\r\n";
	client->sendMessage(message);
}

// Error 432
void ERR_ERRONEUSNICKNAME(Client *client, const std::string &nick)
{
	std::string currentNick = client->getNickname();
	if (currentNick.empty())
		currentNick = "*";
	std::string message = ":localhost 432 " + currentNick + " " + nick + " :Erroneous nickname\r\n";
	client->sendMessage(message);
}

// Error 433
void ERR_NICKNAMEINUSE(Client *client, const std::string &nick)
{
	std::string currentNick = client->getNickname();
	if (currentNick.empty())
		currentNick = "*";
	std::string message = ":localhost 433 " + currentNick + " " + nick + " :Nickname is already in use\r\n";
	client->sendMessage(message);
}

// Error 441
void ERR_USERNOTINCHANNEL(Client *client, Channel *channel)
{
	std::string message = ":localhost 441 " + client->getNickname() + " " + channel->getName() + " :They aren't on that channel\r\n";
	client->sendMessage(message);
}

// Error 442
void ERR_NOTONCHANNEL(Client *client, Channel *channel)
{
	std::string message = ":localhost 442 " + client->getNickname() + " " + channel->getName() + " :You're not on that channel\r\n";
	client->sendMessage(message);
}

// Error 442 (overload for channel name as string)
void ERR_NOTONCHANNEL(Client *client, const std::string &channelName)
{
	std::string message = ":localhost 442 " + client->getNickname() + " " + channelName + " :You're not on that channel\r\n";
	client->sendMessage(message);
}

// Error 443
void ERR_USERONCHANNEL(Client *client, Channel *channel)
{
	std::string message = ":localhost 443 " + client->getNickname() + " " + channel->getName() + " :is already on channel\r\n";
	client->sendMessage(message);
}

// Error 451
void ERR_NOTREGISTERED(Client *client)
{
	std::string message = ":localhost 451 " + client->getNickname() + " :You have not registered\r\n";
	client->sendMessage(message);
}

// Error 461
void ERR_NEEDMOREPARAMS(Client *client, const std::string &command)
{
	std::string message = ":localhost 461 " + client->getNickname() + " " + command + " :Not enough parameters\r\n";
	client->sendMessage(message);
}

// Error 462
void ERR_ALREADYREGISTERED(Client *client)
{
	std::string message = ":localhost 462 " + client->getNickname() + " :You may not reregister\r\n";
	client->sendMessage(message);
}

// Error 464
void ERR_PASSWDMISMATCH(Client *client)
{
	std::string message = ":localhost 464 " + client->getNickname() + " :Password incorrect\r\n";
	client->sendMessage(message);
}

// Error 471
void ERR_CHANNELISFULL(Client *client, Channel *channel)
{
	std::string message = ":localhost 471 " + client->getNickname() + " " + channel->getName() + " :Cannot join channel (+l)\r\n";
	client->sendMessage(message);
}

// Error 473
void ERR_INVITEONLYCHAN(Client *client, Channel *channel)
{
	std::string message = ":localhost 473 " + client->getNickname() + " " + channel->getName() + " :Cannot join channel (+i)\r\n";
	client->sendMessage(message);
}

// Error 475
void ERR_BADCHANNELKEY(Client *client, Channel *channel)
{
	std::string message = ":localhost 475 " + client->getNickname() + " " + channel->getName() + " :Cannot join channel (+k)\r\n";
	client->sendMessage(message);
}

// Error 476
void ERR_BADCHANMASK(Client *client, const std::string &channelName)
{
	std::string message = ":localhost 476 " + client->getNickname() + " " + channelName + " :Bad Channel Mask\r\n";
	client->sendMessage(message);
}

// Error 482
void ERR_CHANOPRIVSNEEDED(Client *client, Channel *channel)
{
	std::string message = ":localhost 482 " + client->getNickname() + " " + channel->getName() + " :You're not channel operator\r\n";
	client->sendMessage(message);
}

// Error 491
void ERR_NOOPERHOST(Client *client)
{
	std::string message = ":localhost 491 " + client->getNickname() + " :No O-lines for your host\r\n";
	client->sendMessage(message);
}

// Error 501
void ERR_UMODEUNKNOWNFLAG(Client *client, char flag)
{
	std::string message = ":localhost 501 " + client->getNickname() + " :Unknown MODE flag '" + std::string(1, flag) + "'\r\n";
	client->sendMessage(message);
}

// Error 502
void ERR_USERDONTMATCH(Client *client)
{
	std::string message = ":localhost 502 " + client->getNickname() + " :Can't change mode for other users\r\n";
	client->sendMessage(message);
}