#pragma once
#include"clsTransactionScreen.h"
#include"clsInputValidate.h"
#include"clsBankClient.h"
#include<string>
#include"clsScreen.h"
#include<iostream>
using namespace std;

class clsWithdrawScreen :protected clsScreen
{
private:
	static string _ReadAccountNumber()
	{
		string accountnumber = "";

		cout << "please enter client accountnumber: ";
		accountnumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(accountnumber))
		{
			cout << "\n account number not found , choose another one: ";
			accountnumber = clsInputValidate::ReadString();
		}
		return accountnumber;

	}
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
	static void ShowWithdrawScreen()
	{
		_DrawScreenHeader("\t  withdraw Screen");
		string accountnumber = _ReadAccountNumber();
		clsBankClient Client1 = clsBankClient::Find(accountnumber);
		_PrintClient(Client1);
		double amount;
		cout << "please enter withdraw amount? :";
		amount = clsInputValidate::ReadNumber<double>();
		char answer = 'n';
		cout << "are you sure you want to perform this transaction?";
		cin >> answer;
		if (tolower(answer) == 'y')
		{
			if (Client1.Withdraw(amount))
			{
				cout << "\n Amount withdrawal successfuly\n";
				cout << "\n new balance is " << Client1.AccountBalance;
			}
			else
			{
				cout << "\ncannot withdraw insufficient balance\n";
				cout << "\n amount to withdraw is : " << amount;
				cout << "\n your balance is : " << Client1.AccountBalance;
			}
			
			
			
		}
		else
		{
			cout << "\n opertation was cancelled.\n";
		}



	}
};


