#include"TicketManager.h"
#include"TicketStorage.h"
#include"ConsoleUI.h"
int main()
{
	TicketStorage ts;
	TicketManager tm;
	ConsoleUI ui(tm);
/*	tm.CreateTicket("Test header", "Test desc");
	tm.CreateTicket("Test header1", "Test desc1");
	tm.CreateTicket("Test header2", "Test desc2");*/
	ui.ShowAllTickets();
	return 0;
}