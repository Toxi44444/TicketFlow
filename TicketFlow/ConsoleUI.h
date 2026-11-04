#pragma once
#include"Ticket.h"
#include<functional>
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
	void ShowOperationResult(bool success)const;
	//Универсальный метод для показа тикетов по статусу и приоритету
	//должен показать все тикеты, которые удовлетворяют переданному условию.
	void ShowFilteredTickets(std::function<bool(const Ticket&)>f)const;
	std::string GetTextInput(std::string msg)const;
	bool AdvanceTicketStatus(int id);
	bool AdvanceTicketPriority(int id);
	bool TryGetIntInput(std::string msg, int& result) const;
	bool SelectStatus(int choice);
	bool SelectPriority(int choice);
	void SetColor(Colors color)const;
	void ResetColor()const;
private:
	TicketManager& manager;
	TicketStorage& storage;
};

