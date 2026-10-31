#pragma once
#include<unordered_map>
#include<string>
#include"Ticket.h"
class TicketManager
{
public:
	int NextID();
	bool CreateTicket(std::string header, std::string description);
	//Метод чтобы найти тикет по его айди 
	const Ticket* FindTicket(int id)const;
	//Перегрузка метода чтобы работать с методами в которых он вызывается и где должно меняться значение
	Ticket* FindTicket(int id);
	bool ChangeStatus(int id, Ticket::Status status);
	bool ChangePriority(int id, Ticket::Priority priority);
	bool ChangeHeader(int id, std::string newHeader);
	bool ChangeDescription(int id, std::string newDescription);
	bool DeleteTicket(int id);
	//Метод который добавляет тикет в мапу.
	//при загрузке TicketStorage создает тикет и передает этому методу
	bool AddLoadedTicket(const Ticket&ticket);
	//Геттер чтобы передать наш мап в класс для сохранения/загрузки
	const std::unordered_map<int,Ticket>& GetTickets()const;
private:
	std::unordered_map<int, Ticket> tickets;
	int nextID = 1;
};

