#include "clsScreen.hpp"


void	clsScreen::_HeadScreen(string Text)
{
	cout << "\t\t\t------------------------------\n";
	cout << "\t\t\t\t" << Text;
	cout <<  "\t\t\t------------------------------\n";
}

void	clsMainScreen::_PerformMainMenueOption(_enMainMenueOption Option)
{
	switch(Option)
	{
		case _enMainMenueOption::eClientsList:
		{
			system("clear");
			_ShowClientsList();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eADDNewClient:
		{
			system("clear");
			_ShowAddNewClient();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eDeleteClient:
		{
			system("clear");
			_ShowDeleteClient();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eFindClient:
		{
			system("clear");
			_ShowFindClient();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eUpdateClient:
		{
			system("clear");
			_ShowUpdateClient();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eManageUsers:
		{
			system("clear");
			_ManageUsers();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eTransactions:
		{
			system("clear");
			_ShowTransactions();
			_GoBackMainMenue();
			break;
		}
		case _enMainMenueOption::eLogout:
		{
			system("clear");
			_Logout();
			_GoBackMainMenue();
			break;
		}

	}
}

void	clsMainScreen::_GoBackMainMenue()
{
	cout << "\t\tPress enykey to back main menue...";
	cin.get();
	cin.get();
	system("clear");
	ShowMainMenue();
}
void	clsMainScreen::_ShowClientsList()
{
	cout << "_ShowClientsList\n";
}
void	clsMainScreen::_ShowAddNewClient()
{
	cout << "_ShowAddNewClient\n";
}
void	clsMainScreen::_ShowDeleteClient()
{
	cout << "_ShowDeleteClient\n";
}
void	clsMainScreen::_ShowUpdateClient()
{
	cout << "_ShowUpdateClient\n";
}
void	clsMainScreen::_ShowFindClient()
{
	cout << "_ShowFindClient\n";
}
void	clsMainScreen::_ShowTransactions()
{
	cout << "_ShowTransactions\n";
}
void	clsMainScreen::_ManageUsers()
{
	cout << "_ManageUsers\n";
}
void	clsMainScreen::_Logout()
{
	cout << "_Logout\n";
}

void	clsMainScreen::ShowMainMenue()
{
	clsScreen::_HeadScreen("Main Screen\n");
	cout  << "\t\t\t==============================\n";
	cout  << "\t\t\t\tMain Screen\n";
	cout  << "\t\t\t==============================\n";
	cout  << "\t\t\t[1]Clients List\n";
	cout  << "\t\t\t[2]AddNew Client\n";
	cout  << "\t\t\t[3]Delete Client\n";
	cout  << "\t\t\t[4]Update Client\n";
	cout  << "\t\t\t[5]Find Client\n";
	cout  << "\t\t\t[6]Transactions\n";
	cout  << "\t\t\t[7]Manage Users\n";
	cout  << "\t\t\t[8]Logout\n";
	cout  << "\t\t\t==============================\n";
	cout << "\t\t\tEnter a number between 1 and 8" << endl;
	_PerformMainMenueOption((_enMainMenueOption)clsInputValidate::ReadIntNumberBetween(1, 8, "Enter a number between 1 and 8: "));
}