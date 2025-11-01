/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   UserRegistry.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: odana <odana@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 16:30:22 by odana             #+#    #+#             */
/*   Updated: 2025/11/01 16:44:10 by odana            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef USER_REGISTRY_HPP
# define USER_REGISTRY_HPP

# include <map>
# include <vector>
# include <string>
# include "Client.hpp"

class UserRegistry 
{
    private:
    
    std::map<int, Client*>  _clientFds;
    std::map<std::string, Client*>  _clientNicks;

    UserRegistry(const UserRegistry& other);
    UserRegistry& operator=(const UserRegistry& other);
    
    public: 
    UserRegistry();
    ~UserRegistry();

    void    addClient(int fd, Client* client);
    void    removeClient(int fd);
    
    Client* getClientFd(int fd);
    Client* getClientNick(const std::string& nick);
    
    bool    isNickAvailable(const std::string& nick) const;
    void    updateNick(Client *client, const std::string& newNick);

    size_t  getClientCount() const;
    std::vector<Client*> getAllClients();
};

#endif