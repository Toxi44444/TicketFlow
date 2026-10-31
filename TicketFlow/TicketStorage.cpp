#include "TicketStorage.h"
#include<fstream>
#include<iostream>
#include <limits>
bool TicketStorage::Save(const std::unordered_map<int, Ticket>& tickets, const std::string& file_name)
{
	std::ofstream fout;
	fout.open(file_name);
	if (!fout.is_open())
	{
		return false;
	}
	for (const auto& ticket : tickets)
	{
		fout << ticket.first << std::endl
			<< ticket.second.GetHeader() << std::endl
			<< ticket.second.GetDescription() << std::endl
			<< static_cast<int>(ticket.second.GetStatus()) << std::endl
			<< static_cast<int>(ticket.second.GetPriority()) << std::endl;
	//static_cast<int>() преобразует значение enum class в тип int.
	//Например, если enum class Status { Open, Check, Close }, то по умолчанию:
	//Open → 0
	//Check → 1
	//Close → 2
	//Числовые значения зависят от назначенных значений перечисления. 
	//Если они не указаны явно, первое значение равно 0, а каждое следующее увеличивается на 1.
	//static_cast<int>() не меняет само перечисление — он лишь преобразует его значение для записи в файл.
	}
	fout.close();
	if (fout)
	{
		return true;
	}
	return false;
}

bool TicketStorage::Load(TicketManager& manager, const std::string& file_name)
{
	int load_id;
	std::string load_header;
	std::string load_description;
	int load_int_status;
	int load_int_priority;
	std::ifstream fin;
	fin.open(file_name);
	if (!fin.is_open())
	{
		return false;
	}
	while (fin>>load_id)
	{
		//Очень страшная вещь по удалению всех символов
		//обычный fin.ignore удаляет 1 символ
		fin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::getline(fin, load_header);
		std::getline(fin, load_description);
		fin >> load_int_status;
		fin >> load_int_priority;
		//Проверяем на корректное считывание всех данных. Если где то не хватает данных
		//загрузка завершается
		if (!fin)
		{
			return false;
		}
		if (load_int_status < 0 || load_int_status > 2)
		{
			return false;
		}
		auto status = static_cast<Ticket::Status>(load_int_status);
		if (load_int_priority < 0 || load_int_priority > 2)
		{
			return false;
		}
		auto priority = static_cast<Ticket::Priority>(load_int_priority);
		Ticket load_ticket(load_id, load_header, load_description);
		load_ticket.SetStatus(status);
		load_ticket.SetPriority(priority);
		//Проверяем  успешность на добавление файла в мап. 
		//Если не добавился тикет завершаем цикл и пишем об ошибке
		if (!manager.AddLoadedTicket(load_ticket))
		{
			return false;
		}
	}
	//Проверка на конец файла. Если все тикеты считались корректно но что то осталось после них
	//метод завершает свою работу и загружает только то что получилось считать. 
	if (!fin.eof())
	{
		return false;
	}
	fin.close();
	return true;
}
