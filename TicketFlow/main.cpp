#include"TicketManager.h"
int main()
{
	TicketManager tm;
	tm.CreateTicket("Test header", "Test desc");
	tm.CreateTicket("Test header1", "Test desc1");
	tm.CreateTicket("Test header2", "Test desc2");
	tm.ChangeHeader(1, "");
	tm.ShowTicket(1);
	return 0;
}