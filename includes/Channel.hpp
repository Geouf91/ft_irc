/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 13:17:20 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/16 12:28:16 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <set>
#include <iostream>
#include "Client.hpp"

// Channel constants
#define DEFAULT_MAX_MEMBERS 50  // Default maximum members per channel

class Channel
{
    private:
        std::string _name;
        std::string _topic;
        std::string _password;
        bool _inviteOnly;
        bool _passwordProtected;
        bool _topicRestricted;
        size_t _maxMembers;
        std::set<Client*> _members;
        std::set<Client*> _invited;
        std::set<Client*> _operators;
        time_t _creationTime;

    public:
        Channel(const std::string &name);
        ~Channel();

        const std::string&          getName() const;
        const std::string&          getTopic() const;
        bool                        isInviteOnly() const;
        bool                        isPasswordProtected() const;
        bool                        isTopicRestricted() const;
        const std::string&          getPassword() const;
        size_t                      getMaxMembers() const;
        const std::set<Client*>&    getOperators() const;
        const std::set<Client*>&    getInvited() const;
        const std::set<Client*>&    getMembers() const;
        time_t                      getCreationTime() const;

        void                        setTopic(const std::string &topic);
        void                        setInviteOnly(bool inviteOnly);
        void                        setPassword(const std::string &password);
        void                        setPasswordProtected(bool passwordProtected);
        void                        setMaxMembers(size_t maxMembers);
        void                        setTopicRestricted(bool topicRestricted);

        void                        addMember(Client *client);
        void                        removeMember(Client *client);
        bool                        hasMember(Client *client) const;
        size_t                      memberCount() const;
        bool                        isOperator(Client *client) const;
        void                        addOperator(Client *client);
        void                        removeOperator(Client *client);
        void                        inviteClient(Client *client);
        void                        uninviteClient(Client *client);
        bool                        isInvited(Client *client) const;

        void                        broadcast(const std::string &message, Client *ignore = NULL);
        void                        broadcastAction(Client *sender, const std::string &cmd, const std::string &args, Client *ignore = NULL);
};