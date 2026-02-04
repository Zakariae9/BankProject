#include "clsBankProject.hpp"
#include "Screens/clsScreen.hpp"
#include <iomanip>

void ReadClientInfo(clsBankClient& Client)
{
    Client.SetFirstName(clsInputValidate::ReadString("Enter a new First Name "));

    Client.SetLastName(clsInputValidate::ReadString("Enter a new Last Name "));

    Client.SetEmail(clsInputValidate::ReadString("Enter a new Email "));

    Client.SetPhone(clsInputValidate::ReadString("Enter a new Phone "));

    Client.SetPinCode(clsInputValidate::ReadString("Enter a new Pin Code "));

    Client.SetAccountBalance(clsInputValidate::ReadFloatNumber("Enter a new Account Balance "));
}

void UpdateClient()
{
    string AccountNumber = "";

    AccountNumber = clsInputValidate::ReadString("\nPlease Enter client Account Number: ");
    
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        AccountNumber = clsInputValidate::ReadString("\nAccount number is not found, choose another one: ");
    }

    clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    Client1.Print();

    cout << "\n\nUpdate Client Info:";
    cout << "\n____________________\n";

  
    ReadClientInfo(Client1);

    clsBankClient::enSaveState SaveResult;

    SaveResult = Client1.Save();

    switch (SaveResult)
    {
    case  clsBankClient::enSaveState::svSucceeded:
    {
        cout << "\nAccount Updated Successfully :-)\n";
        Client1.Print();
        break;
    }
    case clsBankClient::enSaveState::svFaildEmptyObject:
    {
        cout << "\nError account was not saved because it's Empty";
        break;

    }

    }
}

void	AddNewClient()
{
	string	AccountNumber = clsInputValidate::ReadString("Please enter the Account Number\n");

	while (clsBankClient::IsClientExist(AccountNumber) || AccountNumber.empty())
		AccountNumber = clsInputValidate::ReadString("This Account Number is already exist, Enter one never exist\n");

	clsBankClient	NewClient = clsBankClient::AddNewAccount(AccountNumber);

	cout << "\n\nReading new account info\n\n";
	ReadClientInfo(NewClient);
	clsBankClient::enSaveState SaveState = NewClient.Save();
	switch (SaveState)
	{
		case clsBankClient::enSaveState::svFaildEmptyObject:
		{
			cout << "The new empty client can't added:-(\n\n";
			break;
		}
		case clsBankClient::enSaveState::svSucceeded:
		{
			NewClient.Print();
			cout << "Adding new client done well :-)\n\n";
			break;
		}
		default:
			break;
	}
}

void	DeletAccount()
{
	string	AccountNumber = clsInputValidate::ReadString("Enter the Account Number that you want to delet it\n");
	while (!clsBankClient::IsClientExist(AccountNumber))
		AccountNumber = clsInputValidate::ReadString("This Acc.Number is't exist, Enter a valid Acc.Number : ");

	clsBankClient Client = clsBankClient::Find(AccountNumber);
	Client.Print();
	if (Client.Delete())
	{
		Client.Print();
		cout << "deleting client done well :-)\n\n";
	}
	else
		cout << "The empty client can't delete it :-(\n\n";
}

void	PrintClientList(vector <clsBankClient> vClients)
{
	for (clsBankClient &C : vClients)
	{
		cout << left << setw(30) << C.FullName() << " | "
             << left << setw(20) << C.Email() << " | "
             << left << setw(11) << C.Phone() << " | "
             << left << setw(16) << C.AccountNumber() << " | "
             << left << setw(12) << C.GetPinCode() << " | "
             << left << setw(20) << C.GetAccountBalance()
             << "\n";
	}
}

void	ShowClientsList()
{
	vector <clsBankClient> vClients;

	vClients = clsBankClient::GetClients();
	cout << "\n\n===========================================================================================================================\n";
	cout << clsUtils::Tabs(3) << "Clients ("<< vClients.size()<< ")\n";
	cout << "===========================================================================================================================\n";
	cout << left << setw(30) << "Client name" << " | "
		<< left << setw(20) << " Email" << " | "
		<< left << setw(11) << " Phone" << " | "
		<< left << setw(16) << " Acc. Number"<< " | "
		<< left << setw(12) << " Pin code" << " | "
		<< left << setw(20) << "Acc. Balance" << endl;
	cout << "----------------------------------------------------------------------------------------------------------------------------\n";
	if (!vClients.size())
	{
		cout << "The clients not exist\n";
		return ;
	}
	PrintClientList(vClients);
}

void	ShowTotalBalancesList()
{
	vector <clsBankClient> vClients;

	vClients = clsBankClient::GetClients();
	cout << "\n\n===========================================================================================================================\n";
	cout << clsUtils::Tabs(3) << "Balances List \n";
	cout << "===========================================================================================================================\n";
	cout << left << setw(30) << "Client name" << " | "
		<< left << setw(16) << " Acc. Number"<< " | "
		<< left << setw(20) << "Acc. Balance" << endl;
	cout << "----------------------------------------------------------------------------------------------------------------------------\n";
	if (!vClients.size())
	{
		cout << "No client exist in the system\n";
		return ;
	}
	for (clsBankClient &C : vClients)
	{
		cout << left << setw(30) << C.FullName() << " | "
		<< left << setw(16) << C.AccountNumber()<< " | "
		<< left << setw(20) << C.GetAccountBalance() << endl;
	}
		
	cout << "===========================================================================================================================\n";
	cout << clsUtils::Tabs(3) << "Total Balances ("<< clsBankClient::TotalBalances() << ")\n";
	cout << "===========================================================================================================================\n";
}

// for compile the source code use the following command
/*
c++ -Wall -Wextra -Werror -I. -IUtilityLibrary -IUtilityLibrary/clsDate -IUtilityLibrary/InputValidate -IScreens -IPerson \
clsBankProject.cpp Person/clsPerson.cpp UtilityLibrary/clsUtils.cpp \
UtilityLibrary/clsDate/clsDate.cpp UtilityLibrary/clsDate/String/clsString.cpp \
UtilityLibrary/InputValidate/clsInputValidate.cpp GUI.cpp Screens/clsScreen.cpp -g
*/

int main(void)
{
	// ShowClientsList();
	// ShowTotalBalancesList();

	clsMainScreen::ShowMainMenue();

	return 0;
}
