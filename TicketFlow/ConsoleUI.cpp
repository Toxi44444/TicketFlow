#include "ConsoleUI.h"
#include<iostream>
ConsoleUI::ConsoleUI(TicketManager& tm)
	:manager(tm)
{
}
void ConsoleUI::ShowInfoAboutTicket(const Ticket& ticket)const
{
	std::cout << "ID = " << ticket.GetID() << std::endl;
	std::cout << "Info about ticket: \n"
		<< ticket.GetHeader() << std::endl
		<< ticket.GetDescription() << std::endl;
	switch (ticket.GetStatus())
	{
	case Ticket::Status::Open:
		std::cout << "Status - Open" << std::endl;
		break;
	case Ticket::Status::Check:
		std::cout << "Status - Check" << std::endl;
		break;
	case Ticket::Status::Close:
		std::cout << "Status - Close" << std::endl;
		break;
	}
	switch (ticket.GetPriority())
	{
	case Ticket::Priority::Low:
		std::cout << "Priority - Low" << std::endl;
		break;
	case Ticket::Priority::Normal:
		std::cout << "Priority - Normal" << std::endl;
		break;
	case Ticket::Priority::High:
		std::cout << "Priority - High" << std::endl;
		break;
	}
	std::cout << std::endl;
}

void ConsoleUI::ShowAllTickets() const
{
	const auto& tickets = manager.GetTickets();
	if (!tickets.empty())
	{
		for (const auto& ticket: tickets)
		{
			ShowTicket(ticket.first);
		}
	}
	else
	{
		SetColor(Colors::Red);
		std::cout << "Tickets not found!" << std::endl;
		ResetColor();
	}
}

void ConsoleUI::ShowTicket(int id) const
{
	auto*ticket = manager.FindTicket(id);
	if (ticket!=nullptr)
	{
		ShowInfoAboutTicket(*ticket);
	}
	else
	{
		SetColor(Colors::Red);
		std::cout << "Can't find ticket!" << std::endl;
		ResetColor();
	}
	
}

void ConsoleUI::ShowTicketsByStatus(Ticket::Status status) const
{
	bool find{ false };
	const auto& tickets = manager.GetTickets();
	for (const auto& it : tickets)
	{
		if (it.second.GetStatus() == status)
		{
			find = true;
			ShowTicket(it.first);
		}
	}
	if (!find)
	{
		SetColor(Colors::Red);
		std::cout << "Tickets not found!" << std::endl;
		ResetColor();
	}
	std::cout << std::endl;
}

void ConsoleUI::ShowTicketsByPriority(Ticket::Priority priority) const
{
	bool find{ false };
	const auto& tickets = manager.GetTickets();
	for (const auto& it : tickets)
	{
		if (it.second.GetPriority() == priority)
		{
			find = true;
			ShowTicket(it.first);
		}
	}
	if (!find)
	{
		SetColor(Colors::Red);
		std::cout << "Tickets not found!" << std::endl;
		ResetColor();
	}
	std::cout << std::endl;
}

void ConsoleUI::SetColor(Colors color) const
{
	switch (color)
	{
	case ConsoleUI::Colors::Red:
		std::cout << "\033[31m";
		break;
	case ConsoleUI::Colors::Green:
		std::cout << "\033[32m";
		break;
	}
}

void ConsoleUI::ResetColor()const
{
	std::cout << "\033[0m";
}
