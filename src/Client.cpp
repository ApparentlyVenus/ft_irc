/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odana <odana@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 15:21:51 by odana             #+#    #+#             */
/*   Updated: 2025/11/01 16:26:39 by odana            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Client.hpp"

Client::Client(int fd) 
    :   _fd(fd), 
        _state(CONNECTING),
        _passwordVerified(false),
        _operator(false)
{}

Client::Client(int fd, const std::string& hostname)
    :   _fd(fd), 
        _hostname(hostname),
        _state(CONNECTING),
        _passwordVerified(false),
        _operator(false)
{}

Client::~Client() {}

int Client::getFd() const
{
    return (_fd);
}

ClientState Client::getState() const 
{
    return (_state);
}

const std::string&  Client::getNickname() const 
{
    return (_nickname);
}

const std::string&  Client::getUsername() const 
{
    return (_username);
}

const std::string&  Client::getRealname() const 
{
    return (_realname);
}

const std::string&  Client::getHostname() const 
{
    return (_hostname);
}

bool    Client::isPasswordVerified() const 
{
    return (_passwordVerified);
}

bool    Client::isOperator() const 
{
    return (_operator);
}

bool    Client::isRegistered() const
{
    return (getState() == REGISTERED);
}

bool    Client::hasNickname() const
{
    return(!_nickname.empty());
}

bool    Client::hasUsername() const
{
    return(!_username.empty());
}

bool    Client::canRegister() const
{
    return(_passwordVerified && hasNickname() && hasUsername());
}

void    Client::setUsername(const std::string& username)
{
    _username = username;
}

void    Client::setNickname(const std::string& nickname)
{
    _nickname = nickname;
}

void    Client::setRealname(const std::string& realname)
{
    _realname = realname;
}

void    Client::setHostname(const std::string& hostname)
{
    _hostname = hostname;
}

void    Client::setState(ClientState state)
{
    _state = state;
}

void    Client::setPasswordVerified(bool verified)
{
    _passwordVerified = verified;
}

void    Client::setOperator(bool op)
{
    _operator = op;
}

void    Client::joinChannel(const std::string& channelName)
{
    _channels.insert(channelName);
}

void    Client::leaveChannel(const std::string& channelName)
{
    _channels.erase(channelName);
}

bool    Client::isInChannel(const std::string& channelName) const
{
    return (_channels.find(channelName) != _channels.end());
}

const std::set<std::string>&    Client::getChannels() const 
{
    return (_channels);
}

std::string Client::getPrefix() const
{
    return (_nickname + "!" + _username + "@" + _hostname);
}