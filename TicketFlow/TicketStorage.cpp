#include "TicketStorage.h"
#include<fstream>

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
