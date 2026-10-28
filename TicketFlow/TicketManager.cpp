#include "TicketManager.h"
#include<iostream>
int TicketManager::NextID()
{
	return nextID++;
}

void TicketManager::CreateTicket(std::string header, std::string description)
{
	int id = NextID();
	//Создаем временный тикет и его передаем в мапу
	Ticket ticket(id, header, description);
	tickets.emplace(id, ticket);
}

Ticket* TicketManager::FindTicket(int id)
{
	auto it = tickets.find(id);
	if (it!=tickets.end())
	{
		return &it->second;
	}
	else
	{
		return nullptr;
	}
}

void TicketManager::ShowAllTickets() const
{
	//Проверяем на пустой мап, если он пустой срабатывает if
	//так как tickets.empty() вернет true
	if (tickets.empty())
	{
		std::cout << "No tickets found!" << std::endl;
	}
	else
	{
		for (const auto& pair : tickets)
		{
			std::cout << "ID = " << pair.first << std::endl;
			std::cout << "Info about ticket: \n"
				<< pair.second.GetHeader() << std::endl
				<< pair.second.GetDescription() << std::endl;
			switch (pair.second.GetStatus())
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
			switch (pair.second.GetPriority())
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
	}
}
