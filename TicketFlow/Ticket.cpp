#include "Ticket.h"

Ticket::Ticket(int id, std::string header, std::string description)
	:id(id), 
	header(header), 
	description(description),
	status(Status::Open),
	priority(Priority::Normal)
{
}
//======Геттеры======
int Ticket::GetID() const
{
	return id;
}

const std::string& Ticket::GetHeader() const
{
	return header;
}

const std::string& Ticket::GetDescription() const
{
	return description;
}

Ticket::Status Ticket::GetStatus() const
{
	return status;
}

Ticket::Priority Ticket::GetPriority() const
{
	return priority;
}
//======Сеттеры======
void Ticket::SetStatus(Ticket::Status status)
{
	this->status = status;
}

void Ticket::SetPriority(Ticket::Priority priority)
{
	this->priority = priority;
}

bool Ticket::SetHeader(std::string header)
{
	if (!header.empty())
	{
		this->header = header;
		return true;
	}
	return false;
}

bool Ticket::SetDescription(std::string description)
{
	if (!description.empty())
	{
		this->description = description;
		return true;
	}
	return false;
}
