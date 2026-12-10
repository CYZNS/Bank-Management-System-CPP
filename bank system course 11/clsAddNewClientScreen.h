#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsDate.h"
#include"Global.h"
#include"clsScreen.h"
using namespace std;

class clsAddNewClientScreen:protected clsScreen
{
private:
	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "please enter firstname: ";
		Client.FirstName = clsInputValidate::ReadString();
		cout << "please enter lastname: ";
		Client.LastName = clsInputValidate::ReadString();
		cout << "please enter email ";
		Client.Email = clsInputValidate::ReadString();
		cout << "please enter phone: ";
		Client.Phone = clsInputValidate::ReadString();
		cout << "please enter pincode: ";
		Client.PinCode = clsInputValidate::ReadString();
		cout << "please enter accountbalance: ";
		Client.AccountBalance = clsInputValidate::ReadNumber<float>();

	}
	static void _PrintClient(clsBankClient client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << client.FirstName;
		cout << "\nLastName    : " <<client.LastName;
		cout << "\nFull Name   : " <<client.FullName();
		cout << "\nEmail       : " <<client.Email;
		cout << "\nPhone       : " <<client.Phone;
		cout << "\nAcc. Number : " <<client.AccountNumber();
		cout << "\nPassword    : " <<client.PinCode;
		cout << "\nBalance     : " <<client.AccountBalance;
		cout << "\n___________________\n";

		
	}

public:
	static void AddNewClient()
	{

		_DrawScreenHeader("\t Add New Client Screen");

		string accountnumber = "";
		cout << "\nplease enter the accountnumber: ";
		accountnumber = clsInputValidate::ReadString();
		while (clsBankClient::IsClientExist(accountnumber))
		{
			cout << "\naccoutnumber already exist , please try another one: ";
			accountnumber = clsInputValidate::ReadString();
		}

		clsBankClient newclient = clsBankClient::GetAddNewClientObject(accountnumber);

		_ReadClientInfo(newclient);

		clsBankClient::enSaveResults saveresults;
		saveresults = newclient.Save();

		switch (saveresults)
		{
		case clsBankClient::enSaveResults::svSucceeded:
		{
			cout << "\n Account Added successfuly :-) \n";
			_PrintClient(newclient);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{
			cout << "\n error account was not saved because it is an empty object\n";
			break;
		}
		case clsBankClient::enSaveResults::svFailedAccountnumberExists:
		{
			cout << "\n failed because account already in use \n";
			break;
		}


		}

	}
};

