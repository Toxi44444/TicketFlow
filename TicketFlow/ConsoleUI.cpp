#include "ConsoleUI.h"
#include<iostream>
#include<string>
#include"TicketManager.h"
#include"TicketStorage.h"
#include<limits>

ConsoleUI::ConsoleUI(TicketManager& tm, TicketStorage& storage)
	:manager(tm), storage(storage)
{
}

void ConsoleUI::Menu()
{
	bool exit = false;
	do
	{
		std::cout << "===== Menu =====\n"
			<< "[1] Add ticket\n"
			<< "[2] Delete ticket\n"
			<< "[3] Change ticket\n"
			<< "[4] Show ticket\n"
			<< "[0] Save and exit\n";
		SetColor(Colors::Yellow);
		int choose; 
		if (!TryGetIntInput("Choose: ", choose))
		{
			ResetColor();
			return;
		}
		switch (choose)
		{
		case 1:
		{
			std::string enter_header = GetTextInput(">> Enter header: ");
			std::string enter_description = GetTextInput(">> Enter description: ");
			ShowOperationResult(manager.CreateTicket(enter_header, enter_description));
			break;
		}
		case 2:
		{
			int id;
			SetColor(Colors::Yellow);
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				ResetColor();
				return;
			}
			ShowOperationResult(manager.DeleteTicket(id));
			break;
		}
		case 3:
			ChangeTicketMenu();
			break;
		case 4:
			ShowTicketMenu();
			break;
		case 0:
			ShowOperationResult(storage.Save(manager.GetTickets(), "test.txt"));
			exit = true;
			break;
		default:
			break;
		}
	} while (!exit);
}

void ConsoleUI::ChangeTicketMenu()
{
	bool exit_change_ticket_menu = false;
	do
	{
		std::cout << "===== Change Ticket Menu =====\n";
		SetColor(Colors::Red);
		std::cout << "Status and priority change in a strict order!!!" << std::endl
			<< "Status: Open -> Check -> Close" << std::endl
			<< "Priority: Low -> Normal -> High" << std::endl;
		ResetColor();
		std::cout << "[1] Change header\n"
			<< "[2] Change description\n"
			<< "[3] Change status\n"
			<< "[4] Change priority\n"
			<< "[0] Exit\n";
		SetColor(Colors::Yellow);
		int choose;
		if (!TryGetIntInput("Choose: ", choose))
		{
			ResetColor();
			return;
		}
		switch (choose)
		{
		case 1:
		{
			SetColor(Colors::Yellow);
			int id;
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				return;
			}
			std::string new_header = GetTextInput(">> Enter a new header: ");
			ResetColor();
			ShowOperationResult(manager.ChangeHeader(id, new_header));
			break;
		}
		case 2:
		{
			SetColor(Colors::Yellow);
			int id;
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				ResetColor();
				return;
			}
			std::string new_description = GetTextInput(">> Enter a new description: ");
			ResetColor();
			ShowOperationResult(manager.ChangeDescription(id, new_description));
			break;
		}
		case 3:
		{
			SetColor(Colors::Yellow);
			int id;
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				ResetColor();
				return;
			}
			AdvanceTicketStatus(id);
			break;
		}
		case 4:
		{
			SetColor(Colors::Yellow);
			int id;
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				ResetColor();
				return;
			}
			AdvanceTicketPriority(id);
			break;
		}
		case 0:
			exit_change_ticket_menu = true;
			break;
		default:
			break;
		}
	} while (!exit_change_ticket_menu);
}

void ConsoleUI::ShowTicketMenu()
{
	bool exit_in_showticketmenu = false;
	do
	{
		std::cout << "===== Show Ticket Menu =====\n"
			<< "[1] Show one ticket\n"
			<< "[2] Show all tickets\n"
			<< "[3] Show tickets sorted by status\n"
			<< "[4] Show tickets sorted by priority\n"
			<< "[0] Exit\n";
		SetColor(Colors::Yellow);
		int choose;
		if (!TryGetIntInput("Choose: ", choose))
		{
			ResetColor();
			return;
		}
		switch (choose)
		{
		case 1:
		{
			SetColor(Colors::Yellow);
			int id;
			if (!TryGetIntInput(">> For which ticket ID? ", id))
			{
				ResetColor();
				return;
			}
			ShowTicket(id);
			break;
		}
		case 2:
			ShowAllTickets();
			break;
		case 3:
		{
			std::cout << "[1] Open\n"
				<< "[2] Check\n"
				<< "[3] Close\n";
			int status;
			if (!TryGetIntInput(">> Select status:  ", status))
			{
				return;
			}
			ShowOperationResult(SelectStatus(status));
			break;
		}
		case 4:
		{
			std::cout << "[1] Low\n"
				<< "[2] Normal\n"
				<< "[3] High\n";
			int prio;
			if (!TryGetIntInput(">> Select priority:  ", prio))
			{
				return;
			}
			ShowOperationResult(SelectPriority(prio));
			break;
		}
		case 0:
			exit_in_showticketmenu = true;
			break;
		default:
			break;
		}
	} while (!exit_in_showticketmenu);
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

void ConsoleUI::ShowFilteredTickets(std::function<bool(const Ticket&)> f) const
{
	bool find = false;
	const auto& tickets = manager.GetTickets();
	for (const auto& ticket : tickets)
	{
		if (f(ticket.second))
		{
			find = true;
			ShowInfoAboutTicket(ticket.second);
		}

	}
	if (!find)
	{
		SetColor(Colors::Red);
		std::cout << "Tickets not found!" << std::endl;
		ResetColor();
	}
}

std::string ConsoleUI::GetTextInput(std::string msg) const
{
	std::string new_variable;
	SetColor(Colors::Yellow);
	std::cout << msg;
	std::getline(std::cin, new_variable);
	ResetColor();
	return new_variable;
}

bool ConsoleUI::AdvanceTicketStatus(int id)
{
	auto* ticket = manager.FindTicket(id);
	if (ticket != nullptr)
	{
		bool success;
		switch (ticket->GetStatus())
		{
		case Ticket::Status::Open:
			success = manager.ChangeStatus(id, Ticket::Status::Check);
			ShowOperationResult(success);
			return success;
		case Ticket::Status::Check:
			success = manager.ChangeStatus(id, Ticket::Status::Close);
			ShowOperationResult(success);
			return success;
		case Ticket::Status::Close:
			SetColor(Colors::Red);
			std::cout << "The state Close is final and cannot be changed" << std::endl;
			ResetColor();
			return false;
		default:
			return false;
		}
	}
	else
	{
		SetColor(Colors::Red);
		std::cout << "Cant't find ticket!" << std::endl;
		ResetColor();
		return false;
	}
}

bool ConsoleUI::AdvanceTicketPriority(int id)
{
	auto* ticket = manager.FindTicket(id);
	if (ticket != nullptr)
	{
		bool success;
		switch (ticket->GetPriority())
		{
		case Ticket::Priority::Low:
			success = manager.ChangePriority(id, Ticket::Priority::Normal);
			ShowOperationResult(success);
			return success;
		case Ticket::Priority::Normal:
			success = manager.ChangePriority(id, Ticket::Priority::High);
			ShowOperationResult(success);
			return success;
		case Ticket::Priority::High:
			SetColor(Colors::Red);
			std::cout << "The state High is final and cannot be changed" << std::endl;
			ResetColor();
			return false;
		default:
			return false;
		}
	}
	else
	{
		SetColor(Colors::Red);
		std::cout << "Cant't find ticket!" << std::endl;
		ResetColor();
		return false;
	}
}

bool ConsoleUI::TryGetIntInput(std::string msg, int& result) const
{
	bool isValid = false;
	int id;
	do
	{
		std::cout << msg;
		std::cin >> id;
		//Проверка на некорректный ввод
		//Так как cin ожидает увидеть инт а текст не может преобразоваться в число, выбрасывается ошибка
		if (std::cin.fail())
		{
			if (std::cin.eof())
			{
				return false;
			}
			//Очищаем ошибку
			std::cin.clear();
			//Затираем пустую строку
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			SetColor(Colors::Red);
			std::cout << ">> Enter correct ID!" << std::endl;
			ResetColor();
		}
		else
		{
			isValid = true;
		}
	} while (!isValid);
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	result = id;
	return true;
}

bool ConsoleUI::SelectStatus(int choice)
{
	if (choice >= 1 && choice <= 3)
	{
		--choice;
		Ticket::Status status = static_cast<Ticket::Status>(choice);
		ShowFilteredTickets([status](const Ticket& ticket)
			{
				return ticket.GetStatus() == status;
			});
		return true;
	}
	return false;
}

bool ConsoleUI::SelectPriority(int choice)
{
	if (choice >= 1 && choice <= 3)
	{
		--choice;
		Ticket::Priority prio = static_cast<Ticket::Priority>(choice);
		ShowFilteredTickets([prio](const Ticket& ticket)
			{
				return ticket.GetPriority() == prio;
			});
		return true;
	}
	return false;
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
