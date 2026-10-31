#include"TicketManager.h"
#include"TicketStorage.h"
#include"ConsoleUI.h"
int main()
{
	TicketStorage storage;
	TicketManager tm;
	ConsoleUI ui(tm, storage);
	ui.ShowOperationResult(storage.Load(tm, "test.txt"));
	ui.Menu();
	return 0;
}