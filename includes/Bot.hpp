
#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <sstream>
#include <poll.h>
#include <map>
#include <ctime>
#include <cstdlib>
#include <csignal>

class Bot
{
    private:
        int _socket;
        std::string _nickname;
        std::string _serverHost;
        int _serverPort;
        std::string _password;
        std::string _buffer; // For incomplete messages
        std::map<std::string, void (Bot::*)(const std::string &, const std::string &)> _commands;
        
        bool connectToServer();
        void registerToServer();
        void processMessage(const std::string &message);
        void handlePrivmsg(const std::string &sender, const std::string &args);
        void handleInvite(const std::string &sender, const std::string &args);
        void handleJoin(const std::string &sender, const std::string &args);
        void sendMessage(const std::string &message);
        void extractSender(const std::string &message, std::string &sender);
        void extractCommandArgs(const std::string &message, std::string &command, std::string &args);
        
        // Bot commands
        void help(const std::string &channel, const std::string &requester);
        void slotMachine(const std::string &channel, const std::string &requester);
        void flip(const std::string &channel, const std::string &requester);
        void roll(const std::string &channel, const std::string &requester);
        
    public:
        Bot(const std::string &host, int port, const std::string &password);
        ~Bot();
        
        bool start();
        void run();
};