#include "Ticket.h"

Ticket::Ticket(int id, std::string header, std::string description)
	:id(id), 
	header(header), 
	description(description),
	status(Status::Open),
	priority(Priority::Normal)
{
}
