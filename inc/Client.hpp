/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odana <odana@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 20:41:52 by odana             #+#    #+#             */
/*   Updated: 2025/11/01 16:01:53 by odana            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include <string>
# include <set>

enum ClientState
{
    CONNECTING,     // no data just connection
    AUTHENTICATING, // password validated, need nick/user
    REGISTERED      // fully authenticated and can use commands
};

class Client
{
    private:
    
    int         _fd;
    std::string _username;
    std::string _nickname;
    std::string _realname;
    std::string _hostname;
    
    ClientState _state;
    bool        _passwordVerified;
    bool        _operator;

    std::set<std::string> _channels;
    Client(const Client& other);
    Client& operator=(const Client& other);
    
    public:

    Client(int fd);
    Client(int fd, const std::string& hostname);
    ~Client();
    
    int         getFd() const;
    ClientState getState() const;

    const std::string&  getNickname() const;
    const std::string&  getUsername() const;
    const std::string&  getRealname() const;
    const std::string&  getHostname() const;
    
    bool    isPasswordVerified() const;
    bool    isOperator() const;
    bool    isRegistered() const;
    bool    hasNickname() const;    
    bool    hasUsername() const;    
    bool    canRegister() const;    
    
    void    setUsername(const std::string& username);
    void    setNickname(const std::string& nickname);
    void    setRealname(const std::string& realname);
    void    setHostname(const std::string& hostname);
    void    setState(ClientState state);
    void    setPasswordVerified(bool verified);
    void    setOperator(bool op);
    
    void    joinChannel(const std::string& channelName);
    void    leaveChannel(const std::string& channelName);
    bool    isInChannel(const std::string& channelName) const;
    const std::set<std::string>& getChannels() const;
    
    std::string getPrefix() const;
    
};

#endif 