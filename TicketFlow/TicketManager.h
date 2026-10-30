#pragma once
#include<unordered_map>
#include<string>
#include"Ticket.h"
class TicketManager
{
public:
	int NextID();
	void CreateTicket(std::string header, std::string description);
	//Метод чтобы найти тикет по его айди 
	const Ticket* FindTicket(int id)const;
	//Перегрузка метода чтобы работать с методами в которых он вызывается и где должно меняться значение
	Ticket* FindTicket(int id);
	void ShowAllTickets()const;
	void ShowTicket(int id)const;
	void ShowTicketsByStatus(Ticket::Status status)const;
	void ShowTicketsByPriority(Ticket::Priority priority)const;
	void ChangeStatus(int id, Ticket::Status status);
	void ChangePriority(int id, Ticket::Priority priority);
	void ChangeHeader(int id, std::string newHeader);
	void ChangeDescription(int id, std::string newDescription);
	void DeleteTicket(int id);
	//Метод который добавляет тикет в мапу.
	//при загрузке TicketStorage создает тикет и передает этому методу
	bool AddLoadedTicket(const Ticket&ticket);
	//Геттер чтобы передать наш мап в класс для сохранения/загрузки
	const std::unordered_map<int,Ticket>& GetTickets()const;
private:
	std::unordered_map<int, Ticket> tickets;
	int nextID = 1;
};

