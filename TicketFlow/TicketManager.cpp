#include "TicketManager.h"
#include<iostream>
int TicketManager::NextID()
{
	return nextID++;
}

bool TicketManager::CreateTicket(std::string header, std::string description)
{
	if (header.empty() || description.empty())
	{
		return false;
	}
	int id = NextID();
	//Создаем временный тикет и его передаем в мапу
	Ticket ticket(id, header, description);
	/*std::unordered_map::emplace() возвращает std::pair:
	- first — итератор на элемент, который соответствует ключу. Если вставка не произошла из-за существующего ключа, указывает на уже существующий элемент.
	- second — true, если элемент действительно вставлен, иначе false.*/
	auto res = tickets.emplace(id, ticket);
	//Проверка на успешую вставку тикета
	if (res.second)
	{
		return true;
	}
	return false;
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
	bool success = false;
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		return success;
	}
	Ticket::Status old_status = it->GetStatus();
	if (old_status == Ticket::Status::Open && status == Ticket::Status::Check)
	{
		success = true;
	}
	else if (old_status == Ticket::Status::Check && status == Ticket::Status::Close)
	{
		success = true;
	}
	if (success)
	{
		it->SetStatus(status);
	}
	return success;
}

bool TicketManager::ChangePriority(int id, Ticket::Priority priority)
{
	bool success = false;
	auto it = FindTicket(id);
	if (it == nullptr)
	{
		return success;
	}
	Ticket::Priority old_priority = it->GetPriority();
	if (old_priority == Ticket::Priority::Low && priority == Ticket::Priority::Normal)
	{
		success = true;
	}
	else if (old_priority == Ticket::Priority::Normal && priority == Ticket::Priority::High)
	{
		success = true;
	}
	if (success)
	{
		it->SetPriority(priority);
	}
	return success;
}

bool TicketManager::ChangeHeader(int id, std::string newHeader)
{
	auto* ticket = FindTicket(id);
	if (ticket == nullptr)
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
	tickets.emplace(new_id, ticket);
	if (ticket.GetID() >= nextID)
	{
		nextID = ticket.GetID();
		nextID++;
	}
	return true;
}

const std::unordered_map<int, Ticket>& TicketManager::GetTickets() const
{
	return tickets;
}
