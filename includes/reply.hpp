/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reply.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/31 19:04:04 by gburtin           #+#    #+#             */
/*   Updated: 2026/01/12 10:39:45 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <sys/socket.h>
#include "Client.hpp"
#include "Channel.hpp"
#include "colors.hpp"
#include <iostream>

// default
void sendNumeric(Client *client, int code, const std::string &message);
// Reply 001
void RPL_WELCOME(Client *client);
// Reply 002
void RPL_YOURHOST(Client *client);
// Reply 003
void RPL_CREATED(Client *client);
// Reply 004
void RPL_MYINFO(Client *client);
// Reply 332
void RPL_TOPIC(Client *client, Channel *channel);
// Reply 353
void RPL_NAMREPLY(Client *client, Channel *channel);
// Reply 366
void RPL_ENDOFNAMES(Client *client, Channel *channel);
// Reply 331
void RPL_NOTOPIC(Client *client, Channel *channel);
// Reply 341
void RPL_INVITING(Client *client, Channel *channel, Client *invitedClient);
// Reply 221
void RPL_UMODEIS(Client *client, const std::string &modes);
// Reply 324
void RPL_CHANNELMODEIS(Client *client, Channel *channel);
// Reply 329
void RPL_CREATIONTIME(Client *client, Channel *channel);

