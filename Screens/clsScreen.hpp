#include "clsBankProject.hpp"
#include <iomanip>

class	clsScreen
{
protected:
	static void	_HeadScreen(string Text);
};


class	clsMainScreen : protected clsScreen
{
private:
	enum	_enMainMenueOption{eClientsList = 1, eADDNewClient, eDeleteClient, eUpdateClient, 
		eFindClient, eTransactions, eManageUsers, eLogout};
	static	void	_PerformMainMenueOption(_enMainMenueOption Option);
	static	void	_ShowClientsList();
	static	void	_ShowAddNewClient();
	static	void	_ShowDeleteClient();
	static	void	_ShowUpdateClient();
	static	void	_ShowFindClient();
	static	void	_ShowTransactions();
	static	void	_ManageUsers();
	static	void	_Logout();
	static	void	_GoBackMainMenue();
public:
	static	void	ShowMainMenue();
	
};

