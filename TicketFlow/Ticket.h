#pragma once
#include<string>
class Ticket
{
public:
	enum class Status
	{
		Open,Check,Close
	};
	enum class Priority
	{
		Low,Normal,High
	};
	Ticket(int id, std::string header, std::string description);
	//======Геттеры======
	int GetID()const;
	std::string GetHeader()const;
	std::string GetDescription()const;
	Status GetStatus()const;
	Priority GetPriority()const;
private:
	int id;
	std::string header;
	std::string description;
	Status status;
	Priority priority;
};

