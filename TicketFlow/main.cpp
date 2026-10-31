#include"TicketManager.h"
#include"TicketStorage.h"
#include"ConsoleUI.h"
int main()
{
	TicketManager tm;
	ConsoleUI ui(tm);
	ui.Menu();
	return 0;
}