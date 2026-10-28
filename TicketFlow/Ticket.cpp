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

std::string Ticket::GetHeader() const
{
	return header;
}

std::string Ticket::GetDescription() const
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
