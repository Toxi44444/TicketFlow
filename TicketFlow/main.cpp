#include"TicketManager.h"
#include"TicketStorage.h"
int main()
{
	TicketStorage ts;
	TicketManager tm;
	/*tm.CreateTicket("Test header", "Test desc");
	tm.CreateTicket("Test header1", "Test desc1");
	tm.CreateTicket("Test header2", "Test desc2");*/
	ts.Save(tm.GetTickets(), "tickets.txt");
	return 0;
}