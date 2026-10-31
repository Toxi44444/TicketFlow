#pragma once
#include"Ticket.h"
class TicketManager;
class TicketStorage;
class ConsoleUI
{
public:
	enum class Colors
	{
		Red,Green,Yellow
	};
	ConsoleUI(TicketManager&tm, TicketStorage& storage);
	void Menu();
	void ChangeTicketMenu();
	void ShowTicketMenu();
	void ShowInfoAboutTicket(const Ticket&ticket)const;
	void ShowAllTickets()const;
	void ShowTicket(int id)const;
	void ShowTicketsByStatus(Ticket::Status status)const;
	void ShowTicketsByPriority(Ticket::Priority priority)const;
	void ShowOperationResult(bool success)const;
	void SetColor(Colors color)const;
	void ResetColor()const;
private:
	TicketManager& manager;
	TicketStorage& storage;
};

