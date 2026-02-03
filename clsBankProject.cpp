#include "clsBankProject.hpp"


clsBankClient clsBankClient::_ConvertLinetoClientObject(string Line, string Seperator)
{
    vector<string> vClientData;
    vClientData = clsString::Split(Line, Seperator);

    return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
        vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
}

string clsBankClient::_ConverClientObjectToLine(clsBankClient Client, string Seperator)
{
    string stClientRecord = "";
    stClientRecord += Client.FirstName() + Seperator;
    stClientRecord += Client.LastName() + Seperator;
    stClientRecord += Client.Email() + Seperator;
    stClientRecord += Client.Phone() + Seperator;
    stClientRecord += Client.AccountNumber() + Seperator;
    stClientRecord += Client.GetPinCode() + Seperator;
    stClientRecord += to_string(Client.GetAccountBalance());

    return stClientRecord;
}

vector<clsBankClient> clsBankClient::_LoadClientsDataFromFile()
{
    vector<clsBankClient> vClients;
    fstream MyFile;
    MyFile.open("Clients.txt", ios::in);

    if (MyFile.is_open())
    {
        string Line;
        while (getline(MyFile, Line))
        {
            clsBankClient Client = _ConvertLinetoClientObject(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}

void clsBankClient::_SaveCleintsDataToFile(vector<clsBankClient> vClients)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::out);

    string DataLine;
	if (MyFile.is_open())
    {
        for (clsBankClient &C : vClients)
        {
			if (C._DeleteMark)
				continue ;
            DataLine = _ConverClientObjectToLine(C);
            MyFile << DataLine << endl;
        }
        MyFile.close();
    }
}

void clsBankClient::_Update()
{
    vector<clsBankClient> _vClients;
    _vClients = _LoadClientsDataFromFile();

    for (clsBankClient& C : _vClients)
    {
        if (C.AccountNumber() == AccountNumber())
        {
            C = *this;
            break;
        }
    }
    _SaveCleintsDataToFile(_vClients);
}

void clsBankClient::_AddDataLineToFile(string stDataLine)
{
    fstream MyFile;
    MyFile.open("Clients.txt", ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;
        MyFile.close();
    }
}

clsBankClient clsBankClient::_GetEmptyClientObject()
{
    return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
}

clsBankClient::clsBankClient(enMode Mode, string FirstName, string LastName,
    string Email, string Phone, string AccountNumber, string PinCode,
    float AccountBalance) :
    clsPerson(FirstName, LastName, Email, Phone)
{
    _Mode = Mode;
    _AccountNumber = AccountNumber;
    _PinCode = PinCode;
    _AccountBalance = AccountBalance;
}

bool clsBankClient::IsEmpty()
{
    return (_Mode == enMode::EmptyMode);
}

string clsBankClient::AccountNumber()
{
    return _AccountNumber;
}

void clsBankClient::SetPinCode(string PinCode)
{
    _PinCode = PinCode;
}

string clsBankClient::GetPinCode()
{
    return _PinCode;
}

void clsBankClient::SetAccountBalance(float AccountBalance)
{
    _AccountBalance = AccountBalance;
}

float clsBankClient::GetAccountBalance()
{
    return _AccountBalance;
}

void clsBankClient::Print()
{
    cout << "\nClient Card:";
    cout << "\n___________________";
    cout << "\nFirstName   : " << FirstName();
    cout << "\nLastName    : " << LastName();
    cout << "\nFull Name   : " << FullName();
    cout << "\nEmail       : " << Email();
    cout << "\nPhone       : " << Phone();
    cout << "\nAcc. Number : " << _AccountNumber;
    cout << "\nPassword    : " << _PinCode;
    cout << "\nBalance     : " << _AccountBalance;
    cout << "\n___________________\n";
}

clsBankClient	clsBankClient::Find(string AccountNumber, string PinCode)
{
	vector <clsBankClient>	vBankClients;
	fstream					fBankClients;
	string					Line;

	fBankClients.open("Clients.txt", ios::in);
	if (fBankClients.is_open())
	{
		while (getline(fBankClients, Line))
		{
			clsBankClient	Client = _ConvertLinetoClientObject(Line);
			if (Client.AccountNumber() == AccountNumber && (PinCode ==  "" ? true: PinCode == Client.GetPinCode()))
			{
				return Client;
				fBankClients.close();
			}
			vBankClients.push_back(Client);
		}
	}
	return _GetEmptyClientObject();
}


clsBankClient::enSaveState clsBankClient::Save()
{
    switch (_Mode)
    {
  		case enMode::EmptyMode:
  		{
  		    return enSaveState::svFaildEmptyObject;
  		}
  		case enMode::UpdateMode:
  		{
  		    _Update();
  		    return enSaveState::svSucceeded;
  		}
		case enMode::NewMode:
		{
			_AddNew();
			return enSaveState::svSucceeded;
		}
    }
    return enSaveState::svFaildEmptyObject;
}

bool clsBankClient::IsClientExist(string AccountNumber)
{
    clsBankClient Client1 = clsBankClient::Find(AccountNumber);
    return (!Client1.IsEmpty());
}

clsBankClient	clsBankClient::AddNewAccount(string AccountNumber)
{
	return clsBankClient(enMode::NewMode, "", "", "", "", AccountNumber, "", 0);
}


void	clsBankClient::_AddNew()
{
	_AddDataLineToFile(_ConverClientObjectToLine(*this));
}

void	clsBankClient::_MarkClientToDelet(vector <clsBankClient> &vClients)
{
	for (clsBankClient &C: vClients)
	{
		if (C.AccountNumber() == _AccountNumber)
		{
			C._DeleteMark = true;
			return ;
		}
	}
}

bool	clsBankClient::Delete()
{
	vector<clsBankClient> vClients = _LoadClientsDataFromFile();
	string Answer;
	do
	{
		cout << "Enter yes/no\n";
		Answer = clsInputValidate::ReadString("Are you sure you want to delete this account\n");
	} while (Answer != "yes" && Answer != "no");
	if (Answer == "no")
		return false;

	_MarkClientToDelet(vClients);
	_SaveCleintsDataToFile(vClients);
	*this = _GetEmptyClientObject();
	return true;
}

vector <clsBankClient> clsBankClient::GetClients()
{
	return _LoadClientsDataFromFile();
}

double	clsBankClient::TotalBalances()
{
	vector <clsBankClient> vClients = GetClients();
	double	Result = 0;

	for (clsBankClient &C: vClients)
		Result += C.GetAccountBalance();
	return Result;
}

