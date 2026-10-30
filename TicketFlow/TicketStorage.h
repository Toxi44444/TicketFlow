#pragma once
#include"TicketManager.h"
#include<string>
#include<unordered_map>
class TicketStorage
{
public:
	bool Save( const std::unordered_map<int, Ticket>& tickets, const std::string& file_name);
	bool Load(TicketManager& manager, const std::string& file_name);
};

