/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 11:29:17 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/16 11:56:02 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <stdexcept>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <map>
#include <poll.h>

// Server constants
#define PING_TIMEOUT 60        // Seconds before sending PING to idle client
#define PONG_TIMEOUT 120       // Seconds to wait for PONG response
#define POLL_TIMEOUT 30000     // Poll timeout in milliseconds (30s)
#define TIMEOUT_CHECK_INTERVAL 30  // Check for timeouts every 30 seconds

#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <csignal>
#include <cstring>
#include <cerrno>
#include <sstream>
#include "Client.hpp"
#include "Channel.hpp"
#include "utils.hpp"
#include "reply.hpp"
#include "error.hpp"
#include "colors.hpp"

class Server
{

    private:
		typedef void (Server::*CommandHelp)(Client*, const std::vector<std::string>&, const std::string&);
        int                             _port;
        std::string                     _password;
        int                             _listenFd;
        static volatile sig_atomic_t    _isRunning;
        time_t                          _lastTimeoutCheck;

        std::vector<struct pollfd>      _pollFds; // Vector of pollfd structures
        std::map<int, Client*>          _clients; // Map of client fds
        std::map<std::string, Channel*> _channels; // Map of channel names to Channel objects
		std::map<std::string, CommandHelp> _commandHandlers;


        void        setupSocket(int port);
        void        acceptClient();
        void        receiveData(int clientFd);
        void        removeClient(int clientFd);
        void        checkClientTimeouts();
        void        cleanupEmptyChannels();
        void        sendWelcomeMessages(Client *client);
        Channel     *createChannel(const std::string &name);
        Channel     *getChannel(const std::string &name);

        void        processCommand(int fd, const std::string &command);
        void        cmdCap(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdPing(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdPong(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdPass(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdNick(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdUser(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdJoin(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdPrivmsg(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdTopic(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdKick(Client *client, const std::vector<std::string> &args, const std::string &cmd);
        void        cmdInvite(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        cmdMode(Client *client, const std::vector<std::string> &args, const std::string &rawCommand);
        void        processModeChanges(Client *client, Channel *channel, const std::string &modeChanges, const std::vector<std::string> &args);
        void        iMode(Channel *channel, bool adding);
        void        tMode(Channel *channel, bool adding);
        void        kMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args);
        void        oMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args);
        void        lMode(Client *client, Channel *channel, bool adding, size_t &paramIndex, const std::vector<std::string> &args);
	    void		initCommandHelp();

		std::string extractUsername(const std::string &rawUsername);
        std::string extractRealname(const std::vector<std::string> &args);
        

    public:
        Server(const std::string &port, const std::string &password);
        ~Server();

        static void setupSignals();
        static void signalHandler(int signum);

        void        start();
};
