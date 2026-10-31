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
	const std::string& GetHeader()const;
	const std::string& GetDescription()const;
	Status GetStatus()const;
	Priority GetPriority()const;
	//======Сеттеры======
	void SetStatus(Ticket::Status status);
	void SetPriority(Ticket::Priority priority);
	bool SetHeader(std::string header);
	bool SetDescription(std::string description);
private:
	int id;
	std::string header;
	std::string description;
	Status status;
	Priority priority;
};

