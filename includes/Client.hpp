/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 11:29:03 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/14 12:16:22 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include "colors.hpp"
#include <iostream>
#include <cstring>
#include <cerrno>
#include <stdexcept>
#include <sys/socket.h>
#include <ctime>

// Client constants
#define MAX_BUFFER_SIZE 4096   // Maximum buffer size per client

class Channel;

class Client
{
    private:
        int         _fd;
        std::string _buffer;
        bool        _registered;
        bool        _capNegotiating;
        bool        _passwordOk;
        std::string _nickname;
        std::string _username;
        std::string _realname;
        time_t      _lastActivity;
        time_t      _lastPingSent;

    public:
        Client(int fd);

        int                 getFd() const;
        bool                isRegistered() const;
        bool                isCapNegotiating() const;
        void                setCapNegotiating(bool status);
        bool                isPasswordOk() const;
        void                setPasswordOk(bool status);
        const std::string&  getNickname() const;
        const std::string&  getUsername() const;
        const std::string&  getRealname() const;
        void                setRegistered(bool status);
        void                setNickname(const std::string &nick);
        void                setUsername(const std::string &name);
        void                setRealname(const std::string &realname);

        void                appendBuffer(const std::string &data);
        bool                hasCompleteMessage() const;
        std::string         extractMessage();
        bool                tryRegister();

        void                sendMessage(const std::string &message) const;

        // Keepalive/timeout management
        void                updateLastActivity();
        time_t              getLastActivity() const;
        void                setLastPingSent(time_t t);
        time_t              getLastPingSent() const;
};