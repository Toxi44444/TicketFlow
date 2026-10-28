#pragma once
#include<unordered_map>
#include<string>
#include"Ticket.h"
class TicketManager
{
public:
	int NextID();
	void CreateTicket(std::string header, std::string description);
	Ticket* FindTicket(int id);
	void ShowAllTickets()const;
private:
	std::unordered_map<int, Ticket> tickets;
	int nextID = 1;
};

