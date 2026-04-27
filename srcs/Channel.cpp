/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gburtin <gburtin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 13:24:11 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/26 22:39:20 by gburtin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Channel.hpp"

// Constructeur : initialise le channel avec son nom
Channel::Channel(const std::string &name) : _name(name), _topic(""), _inviteOnly(false),
    _passwordProtected(false), _topicRestricted(false), _maxMembers(DEFAULT_MAX_MEMBERS) {
    _creationTime = time(NULL);
}

Channel::~Channel() {}

// Retourne le nom du channel
const std::string& Channel::getName() const { return _name; }

// Retourne le topic du channel
const std::string& Channel::getTopic() const { return _topic; }

// Indique si le channel est en mode invite-only
bool Channel::isInviteOnly() const { return _inviteOnly; }

// Retourne le nombre maximum de membres autorisés dans le channel
size_t Channel::getMaxMembers() const { return _maxMembers; }

// Définit le topic du channel
void Channel::setTopic(const std::string &topic)
{
    _topic = topic;
}

// Définit le mode invite-only du channel
void Channel::setInviteOnly(bool inviteOnly)
{
    _inviteOnly = inviteOnly;
}

// Définit le nombre maximum de membres autorisés dans le channel
void Channel::setMaxMembers(size_t maxMembers)
{
    _maxMembers = maxMembers;
}

// Définit le mot de passe du channel
void Channel::setPassword(const std::string &password)
{
    _password = password;
}

// Définit si le channel est protégé par un mot de passe
void Channel::setPasswordProtected(bool passwordProtected)
{
    _passwordProtected = passwordProtected;
}

// Ajoute un membre au channel
void Channel::addMember(Client *client)
{
    _members.insert(client);
}

// Retire un membre du channel
void Channel::removeMember(Client *client)
{
    _members.erase(client);
}

// Vérifie si un client est membre du channel
bool Channel::hasMember(Client *client) const
{
    return _members.find(client) != _members.end();
}

// Retourne le nombre de membres dans le channel
size_t Channel::memberCount() const
{
    return _members.size();
}

// Vérifie si un client est opérateur du channel
bool Channel::isOperator(Client *client) const
{
    return _operators.find(client) != _operators.end();
}

// Invite un client au channel
void Channel::inviteClient(Client *client)
{
    _invited.insert(client);
}

void Channel::uninviteClient(Client *client)
{
    _invited.erase(client);
}

bool Channel::isInvited(Client *client) const
{
    return _invited.find(client) != _invited.end();
}

// Envoie un message à tous les membres du channel, sauf éventuellement un à ignorer
void Channel::broadcast(const std::string &message, Client *ignore)
{
    // Message should already be formatted as:
    // :sender!user@host PRIVMSG #channel :text
        
    for (std::set<Client*>::iterator it = _members.begin(); it != _members.end(); ++it)
    {
        if (*it != ignore)
            (*it)->sendMessage(message);
    }
}

void Channel::broadcastAction(Client *sender, const std::string &cmd, const std::string &args, Client *ignore)
{
    std::string message = ":" + sender->getNickname() + "!" + sender->getUsername() + "@localhost " + cmd + " " + args + "\r\n";
    broadcast(message, ignore);
}

const std::set<Client*>& Channel::getMembers() const
{
    return (_members);
}

const std::set<Client*>& Channel::getOperators() const
{
    return _operators;
}

const std::set<Client*>& Channel::getInvited() const
{
    return _invited;
}

bool Channel::isPasswordProtected() const
{
    return _passwordProtected;
}

const std::string& Channel::getPassword() const
{
    return _password;
}

bool Channel::isTopicRestricted() const
{
    return _topicRestricted;
}

void Channel::setTopicRestricted(bool topicRestricted)
{
    _topicRestricted = topicRestricted;
}

time_t Channel::getCreationTime() const
{
    return _creationTime;
}

void Channel::addOperator(Client *client)
{
    _operators.insert(client);
}

void Channel::removeOperator(Client *client)
{
    _operators.erase(client);
}