/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 23:18:10 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/14 14:03:37 by salsoysa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"
#include <sys/socket.h>

// Constructeur : initialise le client avec son file descriptor
Client::Client(int fd) : _fd(fd), _registered(false), _capNegotiating(false), _passwordOk(false),
    _lastActivity(time(NULL)), _lastPingSent(0) {}

// Retourne le file descriptor du client
int Client::getFd() const { return _fd; }

// Indique si le client est enregistré (après PASS, NICK et USER)
bool Client::isRegistered() const { return _registered; }

// Indique si le client est en négociation CAP
bool Client::isCapNegotiating() const { return _capNegotiating; }

// Définit si le client est en négociation CAP
void Client::setCapNegotiating(bool status) { _capNegotiating = status; }

// Indique si le client a validé le mot de passe
bool Client::isPasswordOk() const { return _passwordOk; }

// Définit si le client a validé le mot de passe
void Client::setPasswordOk(bool status) { _passwordOk = status; }

// Retourne le nickname du client
const std::string& Client::getNickname() const { return _nickname; }

// Retourne le username du client
const std::string& Client::getUsername() const { return _username; }

// Retourne le realname du client
const std::string& Client::getRealname() const { return _realname; }

// Définit le statut d'enregistrement du client
void Client::setRegistered(bool status) { _registered = status; }

// Définit le nickname du client
void Client::setNickname(const std::string &nick) { _nickname = nick; }

// Définit le username du client
void Client::setUsername(const std::string &name) { _username = name; }

// Définit le realname du client
void Client::setRealname(const std::string &realname) { _realname = realname; }

// Ajoute les données reçues au buffer du client
void Client::appendBuffer(const std::string &data)
{
    // Limite pour éviter les attaques par buffer overflow
    if (_buffer.length() + data.length() > MAX_BUFFER_SIZE)
    {
        _buffer.clear();
        throw std::runtime_error("Buffer overflow - too much data without newline");
    }
    _buffer += data;
}

// Vérifie si le buffer contient au moins un message complet (terminé par \n)
bool Client::hasCompleteMessage() const
{
    return _buffer.find('\n') != std::string::npos;
}

// Extrait et retourne le premier message complet du buffer (supprime \r\n)
std::string Client::extractMessage()
{
    size_t pos = _buffer.find('\n');
    std::string message = _buffer.substr(0, pos);
    _buffer.erase(0, pos + 1);
    
    if (!message.empty() && message[message.length() - 1] == '\r')
        message.erase(message.length() - 1);
    
    return message;
}

// Tente de finaliser l'enregistrement du client si toutes les conditions sont remplies
// Retourne true si l'enregistrement vient juste de se faire
bool Client::tryRegister()
{
    if (!_registered && !_nickname.empty() && !_username.empty() && _passwordOk && !_capNegotiating)
    {
        _registered = true;
        return true;
    }
    return false;
}

// Envoie un message au client
void Client::sendMessage(const std::string &message) const
{
    ssize_t bytesSent = send(_fd, message.c_str(), message.length(), MSG_NOSIGNAL);
    if (bytesSent < 0)
    {
        // Log error but don't throw - let server handle disconnect
        std::cerr << RED "Failed to send message to client fd " << _fd 
                  << ": " << strerror(errno) << RESET << std::endl;
    }
    else if (bytesSent < (ssize_t)message.length())
    {
        // Partial send - rarely happens for small IRC messages
        std::cerr << YELLOW "Partial send to client fd " << _fd 
                  << ": " << bytesSent << "/" << message.length() 
                  << " bytes" << RESET << std::endl;
    }
}

// Met à jour le timestamp de la dernière activité du client
void Client::updateLastActivity()
{
    _lastActivity = time(NULL);
    _lastPingSent = 0;
}

// Retourne le timestamp de la dernière activité du client
time_t Client::getLastActivity() const
{
    return _lastActivity;
}

// Définit le timestamp du dernier PING envoyé au client
void Client::setLastPingSent(time_t t)
{
    _lastPingSent = t;
}

// Retourne le timestamp du dernier PING envoyé au client
time_t Client::getLastPingSent() const
{
    return _lastPingSent;
}
