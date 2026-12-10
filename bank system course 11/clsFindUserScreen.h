#pragma once
#include"clsUser.h"
#include <iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
using namespace std;
class clsFindUserScreen :protected clsScreen
{
private:
	static void _PrintUser(clsUser client)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << client.FirstName;
		cout << "\nLastName    : " << client.LastName;
		cout << "\nFull Name   : " << client.FullName();
		cout << "\nEmail       : " << client.Email;
		cout << "\nPhone       : " << client.Phone;
		cout << "\nUsername : " << client.UserName;
		cout << "\nPassword    : " << client.Password;
		cout << "\permission     : " << client.Permission;
		cout << "\n___________________\n";


	}
public:
	static void ShowFindUserScreen()
	{
		_DrawScreenHeader("\tFind Client Screen");

		string AccountNumber;
		cout << "\nPlease Enter Account Number: ";
		AccountNumber = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(AccountNumber))
		{
			cout << "\nAccount number is not found, choose another one: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsUser Client1 = clsUser::Find(AccountNumber);

		if (!Client1.IsEmpty())
		{
			cout << "\nUser Found :-)\n";
		}
		else
		{
			cout << "\nUser Was not Found :-(\n";
		}

		_PrintUser(Client1);

	}
};

