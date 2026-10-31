#pragma once
#include"Ticket.h"
#include"TicketManager.h"
class Ticket;
class TicketManager;
class ConsoleUI
{
public:
	enum class Colors
	{
		Red,Green
	};
	ConsoleUI(TicketManager&tm);
	void ShowInfoAboutTicket(const Ticket&ticket)const;
	void ShowAllTickets()const;
	void ShowTicket(int id)const;
	void ShowTicketsByStatus(Ticket::Status status)const;
	void ShowTicketsByPriority(Ticket::Priority priority)const;
	void SetColor(Colors color)const;
	void ResetColor()const;
private:
	TicketManager& manager;
};

