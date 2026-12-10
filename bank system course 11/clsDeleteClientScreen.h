#pragma once
#include<iostream>

#include"clsBankClient.h"
#include"clsScreen.h"
#include"clsDate.h"
#include"Global.h"
#include"clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen:protected clsScreen
{
private:
	static void _PrintClient(clsBankClient client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << client.FirstName;
		cout << "\nLastName    : " << client.LastName;
		cout << "\nFull Name   : " << client.FullName();
		cout << "\nEmail       : " << client.Email;
		cout << "\nPhone       : " << client.Phone;
		cout << "\nAcc. Number : " << client.AccountNumber();
		cout << "\nPassword    : " << client.PinCode;
		cout << "\nBalance     : " << client.AccountBalance;
		cout << "\n___________________\n";


	}


public:
	static void ShowDeleteClientScreen()
	{
		

		_DrawScreenHeader("\t Delete Client Screen");

		string accountnumber = "";
		cout << "please enter the account number:";
		accountnumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(accountnumber))
		{
			cout << "\n account number not found , choose another one: ";
			accountnumber = clsInputValidate::ReadString();
		}
		clsBankClient deleteclient = clsBankClient::Find(accountnumber);
		_PrintClient(deleteclient);

		cout << "Are you sure You want to delete? \n";
		char answer = 'n';
		cin >> answer;

		if (tolower(answer) == 'y')
		{
			if (deleteclient.Delete())
			{
				cout << "\n client deleted successfuly!\n";
				_PrintClient(deleteclient);
			}
			else
			{
				cout << "\nerror client was not deleted\n";
			}
		}
	}




};

