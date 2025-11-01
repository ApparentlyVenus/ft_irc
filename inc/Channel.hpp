/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yitani <yitani@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 16:34:35 by yitani            #+#    #+#             */
/*   Updated: 2025/11/01 16:37:06 by yitani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include <string>
# include <vector>
# include <map>
# include <set>
# include "Client.hpp"

class Channel
{
	private:
		std::string	name;                          // "#general"
		std::string	topic;                         // Channel topic
		std::string	key;                           // Password (for +k mode)
		int			_userLimit;                             // Max users (for +l mode)
		std::set<char> _modes;                      // 'i', 't', 'k', 'l'
		std::map<std::string, Client*> _members;    // nickname -> Client*
		std::set<std::string> _operators;           // Operator nicknames
		std::set<std::string> _inviteList;          // Invited users (for +i mode)

	public:
		Channel(const std::string& name);
		
		// Member management
		void addMember(Client* client);
		void removeMember(const std::string& nickname);
		bool hasMember(const std::string& nickname) const;
		
		// Operator management
		void addOperator(const std::string& nickname);
		void removeOperator(const std::string& nickname);
		bool isOperator(const std::string& nickname) const;
		
		// Mode management
		void setMode(char mode, bool enable);
		bool hasMode(char mode) const;
		
		// Topic
		void setTopic(const std::string& topic);
		const std::string& getTopic() const;
		
		// Broadcast to all members
		void broadcast(const std::string& message, Client* exclude = NULL);
		
		// Getters
		const std::string& getName() const;
		const std::map<std::string, Client*>& getMembers() const;
		int getMemberCount() const;
};

#endif