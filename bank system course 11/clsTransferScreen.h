#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"
using namespace std;

class clsTransferScreen : protected clsScreen
{
	static void _PrintClient(clsBankClient client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\FullName   : " << client.FullName();
		cout << "\nAcc. Number : " << client.AccountNumber();
		cout << "\nBalance     : " << client.AccountBalance;
		cout << "\n___________________\n";

	}
	static string _ReadAccountNumber()
	{
		string accountnumber = "";
		cout << "please enter account number to transfer from:";
		accountnumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(accountnumber))
		{
			cout << "account number doesn't exist , enter another account number:\n";
			accountnumber = clsInputValidate::ReadString();
		}
		return accountnumber;
	}
	static float _Readamount(clsBankClient sourceclient)
	{
		cout << "please enter amount to transfer:\n";
		float amount = clsInputValidate::ReadNumber<float>();
		while (amount > sourceclient.AccountBalance)
		{
			cout << "amount exceeds current balance:\n";
			amount = clsInputValidate::ReadNumber<float>();
		}
		return amount;
	}

public:

	static void showTransferscreen()
	{
		_DrawScreenHeader("Transfer Screen");

		clsBankClient sourceclient = clsBankClient::Find(_ReadAccountNumber());
		_PrintClient(sourceclient);
		clsBankClient destinationclient = clsBankClient::Find(_ReadAccountNumber());
		_PrintClient(destinationclient);

		float amount = _Readamount(sourceclient);
		cout << "are you sure you want to perform this operation? y/n";
		char choice = 'n';
		cin >> choice;
		if (tolower(choice) == 'y')
		{
			if (sourceclient.Transfer(amount, destinationclient))
			{
				cout << "transfer done successfuly!";

			}
			else
			{
				"transfer failed\n";
			}
				
		}
		
		_PrintClient(sourceclient);
		_PrintClient(destinationclient);


	}


};

