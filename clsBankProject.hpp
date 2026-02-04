#pragma once
#include "Person/clsPerson.hpp"
#include <fstream>
#include "UtilityLibrary/InputValidate/clsInputValidate.hpp"

class clsBankClient : public clsPerson
{
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1 , NewMode};
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
	bool	_DeleteMark = false;

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#");
    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#");
    static vector<clsBankClient> _LoadClientsDataFromFile();
    static void _SaveCleintsDataToFile(vector<clsBankClient> vClients);
    static clsBankClient _GetEmptyClientObject();
	
	void	_AddNew();
    void _Update();
    void _AddDataLineToFile(string stDataLine);
	void _MarkClientToDelet(vector <clsBankClient> &vClients);

public:
    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance);

    bool IsEmpty();
    string AccountNumber();

    void SetPinCode(string PinCode);
    string GetPinCode();

    void SetAccountBalance(float AccountBalance);
    float GetAccountBalance();

    void Print();

    static clsBankClient Find(string AccountNumber, string PinCode = "");
    static bool IsClientExist(string AccountNumber);

    enum enSaveState { svFaildEmptyObject = 0, svSucceeded = 1 };
    enSaveState Save();

	static clsBankClient	AddNewAccount(string AccountNumber);
	bool	Delete();

	static vector<clsBankClient> GetClients();
	static double	TotalBalances();

};


