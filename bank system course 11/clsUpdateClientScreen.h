#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
using namespace std;
class clsUpdateClientScreen:protected clsScreen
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
	static void UpdateClient()
	{
		

		_DrawScreenHeader("\t Add New Client Screen");

		string accountnumber = "";

		cout << "please enter client accountnumber: ";
		accountnumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(accountnumber))
		{
			cout << "\n account number not found , choose another one: ";
			accountnumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(accountnumber);
		_PrintClient(Client1);

		cout << "\n\n updating client info... ";
		cout << "\n___________________________________\n";
		_ReadClientInfo(Client1);

		clsBankClient::enSaveResults saveresults;
		saveresults = Client1.Save();
		switch (saveresults)
		{
		case clsBankClient::enSaveResults::svSucceeded:
		{
			cout << "client updated successfuly!";
			_PrintClient(Client1);
			break;
		}
		case clsBankClient::enSaveResults::svFaildEmptyObject:
		{


			cout << "\n error account was not saved because it is empty";
			break;
		}

		}


	}

};

