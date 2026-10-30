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

const Ticket* TicketManager::FindTicket(int id)const
{
	auto it = tickets.find(id);
	if (it != tickets.end())
	{
		return &it->second;
	}
	else
	{
		return nullptr;
	}
}

Ticket* TicketManager::FindTicket(int id)
{
	auto it = tickets.find(id);
	if (it != tickets.end())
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

void TicketManager::ShowTicket(int id) const
{
	auto* ticket = FindTicket(id);
	if (ticket == nullptr)
	{
		std::cout << "Can't find ticket!" << std::endl;
		return;
	}
	std::cout << "ID = " << ticket->GetID() << std::endl;
	std::cout << "Info about ticket: \n"
		<< ticket->GetHeader() << std::endl
		<< ticket->GetDescription() << std::endl;
	switch (ticket->GetStatus())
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
	switch (ticket->GetPriority())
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

void TicketManager::ShowTicketsByStatus(Ticket::Status status) const
{
	bool find{ false };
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
		std::cout << "Tickets not found!" << std::endl;
	}
	std::cout << std::endl;
}

void TicketManager::ShowTicketsByPriority(Ticket::Priority priority) const
{
	bool find{ false };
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
		std::cout << "Tickets not found!" << std::endl;
	}
	std::cout << std::endl;
}

void TicketManager::ChangeStatus(int id, Ticket::Status status)
//Здесь Ticket::Status status это новый статус  который мы хотим установить
{
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		std::cout << "Can't change status" << std::endl;
		return;
	}
	Ticket::Status old_status = it->GetStatus();
	if (old_status == Ticket::Status::Open && status == Ticket::Status::Check)
	{
		it->SetStatus(status);
	}
	else if (old_status == Ticket::Status::Check && status == Ticket::Status::Close)
	{
		it->SetStatus(status);
	}
	else
	{
		std::cout << "Status transition is not allowed!" << std::endl;
	}
}

void TicketManager::ChangePriority(int id, Ticket::Priority priority)
{
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		std::cout << "Can't change priority" << std::endl;
		return;
	}
	it->SetPriority(priority);
}

void TicketManager::ChangeHeader(int id, std::string newHeader)
{
	auto* ticket = FindTicket(id);
	if (ticket==nullptr)
	{
		std::cout << "Ticket not found!" << std::endl;
		return;
	}
	bool success = ticket->SetHeader(newHeader);
	if (success)
	{
		std::cout << "Header successfully changed!" << std::endl;
		return;
	}
	std::cout << "Failed to change!" << std::endl;
}

void TicketManager::ChangeDescription(int id, std::string newDescription)
{
	auto* ticket = FindTicket(id);
	if (ticket == nullptr)
	{
		std::cout << "Ticket not found!" << std::endl;
		return;
	}
	bool success = ticket->SetDescription(newDescription);
	if (success)
	{
		std::cout << "Description successfully changed!" << std::endl;
		return;
	}
	std::cout << "Failed to change!" << std::endl;
}

void TicketManager::DeleteTicket(int id)
{
	if (tickets.erase(id))
	{
		std::cout << "Ticket successfully deleted" << std::endl;
	}
	else
	{
		std::cout << "Ticket not found!!" << std::endl;
	}
}

bool TicketManager::AddLoadedTicket(const Ticket& ticket)
{
	auto it = tickets.find(ticket.GetID());
	if (it != tickets.end())
	{
		return false;
	}
	int new_id = ticket.GetID();
	tickets.emplace(new_id,ticket);
	if (ticket.GetID()>=nextID)
	{
		nextID= ticket.GetID();
		nextID++;
	}
	return true;
}

const std::unordered_map<int, Ticket>& TicketManager::GetTickets() const
{
	return tickets;
}
