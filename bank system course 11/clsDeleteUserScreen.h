#pragma once
#include<iostream>

#include"clsUser.h"
#include"clsScreen.h"
#include"clsInputValidate.h"
using namespace std;

class clsDeleteUserScreen :protected clsScreen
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
	static void ShowDeleteUserScreen()
	{
		string accountnumber = "";
		cout << "please enter the account number:";
		accountnumber = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(accountnumber))
		{
			cout << "\n account number not found , choose another one: ";
			accountnumber = clsInputValidate::ReadString();
		}
		clsUser deleteUser = clsUser::Find(accountnumber);
		_PrintUser(deleteUser);

		cout << "Are you sure You want to delete? \n";
		char answer = 'n';
		cin >> answer;

		if (tolower(answer) == 'y')
		{
			if (deleteUser.Delete())
			{
				cout << "\n User deleted successfuly!\n";
				_PrintUser(deleteUser);
			}
			else
			{
				cout << "\nerror User was not deleted\n";
			}
		}
	}




};

