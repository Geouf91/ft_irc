/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 18:38:33 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/16 12:16:17 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <sys/socket.h>
#include "Client.hpp"
#include "Channel.hpp"
#include "colors.hpp"
#include <iostream>
#include <unistd.h>

// default
// void errorMessage(int clientFd, const std::string &reason);
// Error 401
void ERR_NOSUCHNICK(Client *client, std::string nick);
// Error 403
void ERR_NOSUCHCHANNEL(Client *client, const std::string &channelName);
// Error 404
void ERR_CANNOTSENDTOCHAN(Client *client, Channel *channel);
// Error 411
void ERR_NORECIPIENT(Client *client, const std::string &command);
// Error 412
void ERR_NOTEXTTOSEND(Client *client);
// Error 421
void ERR_UNKNOWNCOMMAND(Client *client, const std::string &command);
// Error 431
void ERR_NONICKNAMEGIVEN(Client *client);
// Error 432
void ERR_ERRONEUSNICKNAME(Client *client, const std::string &nick);
// Error 433
void ERR_NICKNAMEINUSE(Client *client, const std::string &nick);
// Error 441
void ERR_USERNOTINCHANNEL(Client *client, Channel *channel);
// Error 442
void ERR_NOTONCHANNEL(Client *client, Channel *channel);
void ERR_NOTONCHANNEL(Client *client, const std::string &channelName);
// Error 443
void ERR_USERONCHANNEL(Client *client, Channel *channel);
// Error 451
void ERR_NOTREGISTERED(Client *client);
// Error 461
void ERR_NEEDMOREPARAMS(Client *client, const std::string &command);
// Error 462
void ERR_ALREADYREGISTERED(Client *client);
// Error 464
void ERR_PASSWDMISMATCH(Client *client);
// Error 471
void ERR_CHANNELISFULL(Client *client, Channel *channel);
// Error 473
void ERR_INVITEONLYCHAN(Client *client, Channel *channel);
// Error 475
void ERR_BADCHANNELKEY(Client *client, Channel *channel);
// Error 476
void ERR_BADCHANMASK(Client *client, const std::string &channelName);
// Error 482
void ERR_CHANOPRIVSNEEDED(Client *client, Channel *channel);
// Error 491
void ERR_NOOPERHOST(Client *client);
// Error 501
void ERR_UMODEUNKNOWNFLAG(Client *client, char flag);
// Error 502
void ERR_USERDONTMATCH(Client *client);