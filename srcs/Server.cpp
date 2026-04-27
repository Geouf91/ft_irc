/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gburtin <gburtin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 13:42:49 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/29 18:12:31 by gburtin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include "utils.hpp"
#include "Bot.hpp"
#include <csignal>

volatile sig_atomic_t Server::_isRunning = 1;

// Configure les gestionnaires de signaux pour SIGINT (Ctrl+C) et SIGTERM
void Server::setupSignals()
{
    struct sigaction sa;
    sa.sa_handler = Server::signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
	signal(SIGPIPE, SIG_IGN);
}

// Gestionnaire de signal : arrête proprement la boucle principale du serveur
void Server::signalHandler(int signum)
{
    (void)signum;
    std::cout << "\n" << RED "Shutting down server..." << RESET << std::endl;
    _isRunning = 0;
}

// Constructeur : valide le port et initialise le socket d'écoute
Server::Server(const std::string &port, const std::string &password) : _password(password),_listenFd(-1), _lastTimeoutCheck(0)
{
    this->_port = std::atoi(port.c_str());
    if (this->_port < 1024 || this->_port > 65535)
        throw std::invalid_argument("Port must be between 1024 and 65535"); // 0-1023 reserved, >65535 invalid
    
    this->setupSocket(this->_port);
    
    // Initialize command handlers map
    this->initCommandHelp();
}

// Destructeur : ferme tous les clients et le socket d'écoute
Server::~Server()
{
    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        close(it->first);
        delete it->second;
    }

    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
        delete it->second;

    if (this->_listenFd != -1)
        close(this->_listenFd);
}

// Crée et configure le socket d'écoute (non-bloquant, réutilisable) et le met en écoute
void Server::setupSocket(int port)
{
    // Create socket
    _listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_listenFd < 0)
        throw std::runtime_error("Failed to create socket");

    // Set socket options
    int yes = 1;
    if (setsockopt(_listenFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0)
    {
        close(_listenFd);
        throw std::runtime_error("Failed to set socket options");
    }

    // Set fd non-blocking
    if (fcntl(_listenFd, F_SETFL, O_NONBLOCK) < 0)
    {
        close(_listenFd);
        throw std::runtime_error("Failed to set socket to non-blocking");
    }

    // address struct configuration
    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    // Bind socket to address and port
    if (bind(_listenFd, (struct sockaddr*)&addr, sizeof(addr)) < 0)
    {
        close(_listenFd);
        throw std::runtime_error("Failed to bind socket");
    }

    // Start listening
    if (listen(_listenFd, SOMAXCONN) < 0)
    {
        close(_listenFd);
        throw std::runtime_error("Failed to listen on socket");
    }

    // Add listening socket to poll fds
    pollfd pfd;
    pfd.fd = _listenFd;
    pfd.events = POLLIN;
	pfd.revents = 0;
    _pollFds.push_back(pfd);

    std::cout << GREEN "Socket setup complete, listening on port " << port << RESET << std::endl;
}

// Boucle principale : attend les événements avec poll() et traite les connexions/données
void Server::start()
{
    std::cout << GREEN "Server starting on port " << this->_port << " with password '" << this->_password << "'" << RESET << std::endl;
    while (_isRunning)
    {
        // Poll with timeout instead of infinite wait
        int pollResult = poll(&_pollFds[0], _pollFds.size(), POLL_TIMEOUT);
        
        if (pollResult < 0)
        {
            if (errno == EINTR)
                continue;
            std::cerr << RED "Poll error" << RESET << std::endl;
            break;
        }

        // Check for client timeouts regularly (regardless of poll result)
        time_t now = time(NULL);
        if (_lastTimeoutCheck == 0 || (now - _lastTimeoutCheck) >= TIMEOUT_CHECK_INTERVAL)
        {
            checkClientTimeouts();
            _lastTimeoutCheck = now;
        }

        // If poll timed out with no activity, continue to next iteration
        if (pollResult == 0)
            continue;

        // Process active file descriptors
        for (size_t i = 0; i < _pollFds.size(); ++i)
        {
            if (_pollFds[i].revents & POLLIN)
            {
                if (_pollFds[i].fd == _listenFd)
                    this->acceptClient();
                else
                    this->receiveData(_pollFds[i].fd);
            }
        }
    }
}

// Accepte une nouvelle connexion client et l'ajoute à la liste des clients surveillés
void Server::acceptClient()
{
    sockaddr_in clientAddr;
    socklen_t clientLen = sizeof(clientAddr);
    int clientFd = accept(_listenFd, (struct sockaddr*)&clientAddr, &clientLen);
    if (clientFd < 0)
    {
        std::cerr << RED "Failed to accept client" << RESET << std::endl;
        return;
    }

    if (fcntl(clientFd, F_SETFL, O_NONBLOCK) < 0)
    {
        std::cerr << RED "Failed to set client socket to non-blocking" << RESET << std::endl;
        close(clientFd);
        return;
    }

    try
    {
        Client *newClient = new Client(clientFd);
        _clients[clientFd] = newClient;
        
        pollfd pfd;
        pfd.fd = clientFd;
        pfd.events = POLLIN;
		pfd.revents = 0;
        _pollFds.push_back(pfd);
        
        std::cout << GREEN "Accepted new client with fd " << clientFd << RESET << std::endl;
    }
    catch (const std::exception& e)
    {
        close(clientFd);
        std::cerr << RED "Failed to add client: " << e.what() << RESET << std::endl;
    }
}

// Reçoit les données d'un client, les bufferise et extrait les messages complets
void Server::receiveData(int clientFd)
{
    char buffer[512];
    ssize_t bytesRead = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
    if (bytesRead <= 0)
    {
        this->removeClient(clientFd);
        return;
    }

    // Update activity timestamp - client is alive
    _clients[clientFd]->updateLastActivity();

    buffer[bytesRead] = '\0';
    
    try
    {
        _clients[clientFd]->appendBuffer(buffer);
    }
    catch (const std::exception &e)
    {
        std::cerr << RED "Client " << clientFd << " buffer overflow, disconnecting" << RESET << std::endl;
        this->removeClient(clientFd);
        return;
    }

    while (_clients[clientFd]->hasCompleteMessage())
    {
        std::string message = _clients[clientFd]->extractMessage();
        // DEBUG
        std::cout << CYAN "Received from fd " << clientFd << ": " << message << RESET << std::endl;
        this->processCommand(clientFd, message);
        
        // Vérifier si le client existe toujours après processCommand
        if (_clients.find(clientFd) == _clients.end())
            return;
    }
}

// Déconnecte un client : ferme le socket, libère la mémoire et retire des structures de surveillance
void Server::removeClient(int clientFd)
{
    std::cout << RED "Client disconnected with fd " << clientFd << RESET << std::endl;
    
    // Remove client from all channels
    Client *client = _clients[clientFd];
    if (client)
    {
        std::vector<std::string> channelsToDelete;
        for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
        {
            if (it->second->hasMember(client))
            {
                it->second->removeMember(client);
                if (it->second->memberCount() == 0)
                    channelsToDelete.push_back(it->first);
            }
        }
        // Delete empty channels
        for (size_t i = 0; i < channelsToDelete.size(); ++i)
        {
            std::cout << YELLOW "Deleting empty channel: " << channelsToDelete[i] << RESET << std::endl;
            delete _channels[channelsToDelete[i]];
            _channels.erase(channelsToDelete[i]);
        }
    }
    
    close(clientFd);
    delete _clients[clientFd];
    _clients.erase(clientFd);

    for (size_t i = 0; i < _pollFds.size(); ++i)
    {
        if (_pollFds[i].fd == clientFd)
        {
            _pollFds.erase(_pollFds.begin() + i);
            break;
        }
    }
}

// Vérifie périodiquement les clients inactifs et gère les timeouts PING/PONG
void Server::checkClientTimeouts()
{
    time_t now = time(NULL);
    std::vector<int> toRemove;

    for (std::map<int, Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it)
    {
        Client *client = it->second;
        int clientFd = it->first;

        if (!client->isRegistered())
            continue;

        time_t lastActivity = client->getLastActivity();
        time_t lastPingSent = client->getLastPingSent();

        // Case 1: Client has been idle and we haven't sent a PING yet
        if (lastPingSent == 0 && (now - lastActivity) > PING_TIMEOUT)
        {
            std::string pingMsg = "PING :keepalive\r\n";
            client->sendMessage(pingMsg);
            client->setLastPingSent(now);
            std::cout << YELLOW "Sent PING to idle client " << client->getNickname() 
                      << " (fd " << clientFd << ")" << RESET << std::endl;
        }
        // Case 2: We sent a PING and client hasn't responded
        else if (lastPingSent > 0 && (now - lastPingSent) > PONG_TIMEOUT)
        {
            std::cout << RED "Client " << client->getNickname() << " (fd " << clientFd 
                      << ") ping timeout - disconnecting" << RESET << std::endl;
            
            // Send error message before disconnecting
            std::string errorMsg = "ERROR :Closing Link: (Ping timeout: 120 seconds)\r\n";
            client->sendMessage(errorMsg);
            
            toRemove.push_back(clientFd);
        }
    }

    // Remove timed-out clients
    for (size_t i = 0; i < toRemove.size(); i++)
        removeClient(toRemove[i]);
}

// Crée un nouveau channel et l'ajoute à la map des channels
Channel *Server::createChannel(const std::string &name)
{
    Channel *channel = new Channel(name);
    _channels[name] = channel;
    return channel;
}

// Retourne un pointeur vers le channel existant ou nullptr s'il n'existe pas
Channel *Server::getChannel(const std::string &name)
{
    std::map<std::string, Channel*>::iterator it = _channels.find(name);
    if (it != _channels.end())
        return it->second;
    else
        return NULL;
}

// Supprime les channels vides
void Server::cleanupEmptyChannels()
{
    std::vector<std::string> channelsToDelete;
    for (std::map<std::string, Channel*>::iterator it = _channels.begin(); it != _channels.end(); ++it)
    {
        if (it->second->memberCount() == 0)
            channelsToDelete.push_back(it->first);
    }
    
    for (size_t i = 0; i < channelsToDelete.size(); ++i)
    {
        std::cout << YELLOW "Deleting empty channel: " << channelsToDelete[i] << RESET << std::endl;
        delete _channels[channelsToDelete[i]];
        _channels.erase(channelsToDelete[i]);
    }
}

// Envoie les messages de bienvenue au client nouvellement enregistré
void Server::sendWelcomeMessages(Client *client)
{
    RPL_WELCOME(client);
    RPL_YOURHOST(client);
    RPL_CREATED(client);
    RPL_MYINFO(client);
    std::cout << GREEN "Client [fd:" << client->getFd() << "] registered as '" 
        << client->getNickname() << "!" << client->getUsername() 
        << "@localhost'" << RESET << std::endl;
}

// Extrait et nettoie le username selon les standards IRC
std::string Server::extractUsername(const std::string &rawUsername)
{
    std::string cleanUsername = sanitizeUsername(rawUsername, 10);
    if (cleanUsername.empty())
        cleanUsername = "~user";
    return cleanUsername;
}

// Extrait le realname depuis les arguments de la commande USER
std::string Server::extractRealname(const std::vector<std::string> &args)
{
    std::string realname;
    if (args.size() >= 5 && args[4][0] == ':')
    {
        realname = args[4].substr(1);
        for (size_t i = 5; i < args.size(); ++i)
            realname += " " + args[i];
    }
    else if (args.size() >= 5)
    {
        realname = args[4];
    }
    return realname;
}
