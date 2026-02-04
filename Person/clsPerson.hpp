#pragma once

#include "UtilityLibrary/clsUtils.hpp"

class clsPerson
{

private:
	string	_FirstName;
	string	_LastName;
	string	_Phone;
	string	_Email;
public:

	clsPerson(string FirstName, string LastName, string Email, string Phone);
	
	void	SetFirstName(string FirstName);
	string	FirstName();
	void	SetLastName(string LastName);
	string	LastName();
	string	FullName();
	void	SetPhone(string Phone);
	string	Phone();
	void	SetEmail(string Email);
	string	Email();

};
