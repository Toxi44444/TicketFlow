#include "ConsoleUI.h"
#include<iostream>
#include<string>
#include"TicketManager.h"

ConsoleUI::ConsoleUI(TicketManager& tm)
	:manager(tm)
{
}

void ConsoleUI::Menu()
{
	int choose;
	bool exit = false;
	do
	{
		std::cout << "===== Menu =====\n"
			<< "[1] Add ticket\n"
			<< "[2] Change ticket\n"
			<< "[3] Show ticket\n"
			<< "[0] Save and exit\n";
		SetColor(Colors::Yellow);
		std::cout << "Choose option in menu: ";
		std::cin >> choose;
		ResetColor();
		switch (choose)
		{
		case 1:
		{
			std::string enter_header;
			std::string enter_description;
			SetColor(Colors::Yellow);
			std::cout << "Enter header: ";
			std::cin.ignore();
			std::getline(std::cin, enter_header);
			std::cout << "Enter description: ";
			std::getline(std::cin, enter_description);
			ResetColor();
			ShowOperationResult(manager.CreateTicket(enter_header, enter_description));
			break;
		}
		case 2:
			ChangeTicketMenu();
			break;
		case 3:
			ShowTicketMenu();
			break;
		case 0:
			exit = true;
			break;
		default:
			break;
		}
	} while (!exit);
}

void ConsoleUI::ChangeTicketMenu()
{
	int choose;
	std::cout << "===== Change Ticket Menu =====\n"
		<< "[1] Change header\n"
		<< "[2] Change description\n"
		<< "[3] Change status\n"
		<< "[4] Change priority\n"
		<< "[0] Exit\n";
	SetColor(Colors::Yellow);
	std::cout << "Choose: ";
	std::cin >> choose;
	ResetColor();
	switch (choose)
	{
	case 1:
		break;
	case 2:
		break;
	case 3:
		break;
	case 4:
		break;
	case 0:
		break;
	default:
		break;
	}
}

void ConsoleUI::ShowTicketMenu()
{
	int choose;
	std::cout << "===== Show Ticket Menu =====\n"
		<< "[1] Show one ticket\n"
		<< "[2] Show all tickets\n"
		<< "[3] Show tickets sorted by status\n"
		<< "[4] Show tickets sorted by priority\n"
		<< "[0] Exit\n";
	SetColor(Colors::Yellow);
	std::cout << "Choose: ";
	std::cin >> choose;
	ResetColor();
	switch (choose)
	{
	case 1:
	{
		SetColor(Colors::Yellow);
		std::cout << "Under which ID should the ticket be displayed? ";
		int select_id;
		std::cin >> select_id;
		ResetColor();
		ShowTicket(select_id);
		break;
	}
	case 2:
		ShowAllTickets();
		break;
	case 3:
		break;
	case 4:
		break;
	case 0:
		break;
	default:
		break;
	}
}

void ConsoleUI::ShowInfoAboutTicket(const Ticket& ticket)const
{
	std::cout << "===== Info about ticket =====" << std::endl;
	std::cout << ">> ID = " << ticket.GetID() << std::endl
		<< ">> Header: " << ticket.GetHeader() << std::endl
		<< ">> Description: " << ticket.GetDescription() << std::endl;
	switch (ticket.GetStatus())
	{
	case Ticket::Status::Open:
		std::cout << ">> Status - Open" << std::endl;
		break;
	case Ticket::Status::Check:
		std::cout << ">> Status - Check" << std::endl;
		break;
	case Ticket::Status::Close:
		std::cout << ">> Status - Close" << std::endl;
		break;
	}
	switch (ticket.GetPriority())
	{
	case Ticket::Priority::Low:
		std::cout << ">> Priority - Low" << std::endl;
		break;
	case Ticket::Priority::Normal:
		std::cout << ">> Priority - Normal" << std::endl;
		break;
	case Ticket::Priority::High:
		std::cout << ">> Priority - High" << std::endl;
		break;
	}
	std::cout << std::endl;
}

void ConsoleUI::ShowAllTickets() const
{
	const auto& tickets = manager.GetTickets();
	if (!tickets.empty())
	{
		for (const auto& ticket : tickets)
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
	auto* ticket = manager.FindTicket(id);
	if (ticket != nullptr)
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

void ConsoleUI::ShowOperationResult(bool success) const
{
	if (success)
	{
		SetColor(Colors::Green);
		std::cout << "Success!" << std::endl;
		ResetColor();
	}
	else
	{
		SetColor(Colors::Red);
		std::cout << "Failed!" << std::endl;
		ResetColor();
	}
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
	case ConsoleUI::Colors::Yellow:
		std::cout << "\033[33m";
		break;
	}
}

void ConsoleUI::ResetColor()const
{
	std::cout << "\033[0m";
}
