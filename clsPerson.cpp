#include "clsPerson.hpp"

clsPerson::clsPerson(string FirstName, string LastName, string Email, string Phone)
{
	_FirstName = FirstName;
	_LastName = LastName;
	_Phone = Phone;
	_Email = Email;
}

string	clsPerson::FullName()
{
	return _FirstName + ' ' + _LastName;
}

void	clsPerson::SetFirstName(string FirstName)
{
	_FirstName = FirstName;
}
string	clsPerson::FirstName()
{
	return _FirstName;
}
void	clsPerson::SetLastName(string LastName)
{
	_LastName = LastName;
}
string	clsPerson::LastName()
{
	return _LastName;
}
void	clsPerson::SetPhone(string Phone)
{
	_Phone = Phone;
}
string	clsPerson::Phone()
{
	return _Phone;
}
void	clsPerson::SetEmail(string Email)
{
	_Email = Email;
}
string	clsPerson::Email()
{
	return _Email;
}
