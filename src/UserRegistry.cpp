/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   UserRegistry.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odana <odana@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 16:36:51 by odana             #+#    #+#             */
/*   Updated: 2025/11/01 16:59:17 by odana            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/UserRegistry.hpp"

UserRegistry::UserRegistry() {}

UserRegistry::~UserRegistry() 
{
    for (std::map<int, Client*>::iterator it = _clientFds.begin();
        it != _clientFds.end(); ++it)
    {
        delete it->second;
    }
    _clientFds.clear();
    _clientNicks.clear();
}

void    UserRegistry::addClient(int fd, Client* client)
{
    if (!client)
        return ;

    _clientFds[fd] = client;
    if (client->hasNickname())
        _clientNicks[client->getNickname()] = client;
}

void    UserRegistry::removeClient(int fd)
{
    std::map<int, Client*>::iterator it = _clientFds.find(fd);
    if (it == _clientFds.end())
        return ;

    Client* client = it->second;

    _clientFds.erase(it);
    if (client->hasNickname())
        _clientNicks.erase(client->getNickname());
    
    delete client;
}

Client* UserRegistry::getClientFd(int fd)
{
    std::map<int, Client*>::iterator it = _clientFds.find(fd);
    if (it == _clientFds.end())
        return (NULL);
    return it->second;
}


Client* UserRegistry::getClientNick(const std::string& nickname)
{
    std::map<std::string, Client*>::iterator it = _clientNicks.find(nickname);
    if (it == _clientNicks.end())
        return (NULL);
    return (it->second);
}

bool    UserRegistry::isNickAvailable(const std::string& nick) const 
{
    return (_clientNicks.find(nick) == _clientNicks.end());
}

void    UserRegistry::updateNick(Client* client, const std::string& newNick)
{
    if (!client)
        return ;
    
    if (client->hasNickname())
        _clientNicks.erase(client->getNickname());
    
    client->setNickname(newNick);
    _clientNicks[newNick] = client;
}

size_t  UserRegistry::getClientCount() const
{
    return (_clientFds.size());
}

std::vector<Client*>    UserRegistry::getAllClients()
{
    std::vector<Client*> clients;
    for (std::map<int, Client*>::iterator it = _clientFds.begin();
        it != _clientFds.end(); ++it)
    {
        clients.push_back(it->second);
    }
    return (clients);
}