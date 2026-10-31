#include "TicketManager.h"
#include<iostream>
int TicketManager::NextID()
{
	return nextID++;
}

bool TicketManager::CreateTicket(std::string header, std::string description)
{
	int id = NextID();
	//Создаем временный тикет и его передаем в мапу
	Ticket ticket(id, header, description);
	tickets.emplace(id, ticket);
	return true;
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

bool TicketManager::ChangeStatus(int id, Ticket::Status status)
//Здесь Ticket::Status status это новый статус  который мы хотим установить
{
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		return false;
	}
	Ticket::Status old_status = it->GetStatus();
	if (old_status == Ticket::Status::Open && status == Ticket::Status::Check)
	{
		it->SetStatus(status);
		return true;
	}
	else if (old_status == Ticket::Status::Check && status == Ticket::Status::Close)
	{
		it->SetStatus(status);
		return true;
	}
	else
	{
		return false;
	}
}

bool TicketManager::ChangePriority(int id, Ticket::Priority priority)
{
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		return false;
	}
	it->SetPriority(priority);
	return true;
}

bool TicketManager::ChangeHeader(int id, std::string newHeader)
{
	auto* ticket = FindTicket(id);
	if (ticket==nullptr)
	{
		return false;
	}
	//так как метод SetHeader возвращает true/false мы можем сразу вернуть этот результат
	return ticket->SetHeader(newHeader);
}

bool TicketManager::ChangeDescription(int id, std::string newDescription)
{
	auto* ticket = FindTicket(id);
	if (ticket == nullptr)
	{
		return false;
	}
	//Аналогично хеддеру
	return ticket->SetDescription(newDescription);
}

bool TicketManager::DeleteTicket(int id)
{
	if (tickets.erase(id))
	{
		return true;
	}
	return false;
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
