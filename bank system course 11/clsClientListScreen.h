#pragma once
#include<iostream>
#include"clsBankClient.h"
#include"clsScreen.h"
#include"clsDate.h"
#include<string>
#include<vector>
#include<iomanip>
using namespace std;

class clsClientListScreen:protected clsScreen
{
private:

	static void PrintClientRecordLine(clsBankClient Client)
	{
		cout << "| " << left << setw(15) << Client.AccountNumber();
		cout << "| " << left << setw(20) << Client.FullName();
		cout << "| " << left << setw(10) << Client.Phone;
		cout << "| " << left << setw(20) << Client.Email;
		cout << "| " << left << setw(10) << Client.PinCode;
		cout << "| " << left << setw(12) << Client.AccountBalance;

	}
public:


	static void ShowClientList()
	{
	
		vector<clsBankClient> vclient = clsBankClient::GetClientsList();

		string title = "\t Client List screen";
		string subtitle = "\t    (" + to_string(vclient.size()) + ") Client(s) \n";

		_DrawScreenHeader(title, subtitle);

		cout << "\n\t\t\t\t\tClient List( " << vclient.size() << ") Client(s)\n\n";
		cout << "_______________________________________________________________________________________________________\n";
		cout << "| " << left << setw(15) << "Account number";
		cout << "| " << left << setw(20) << "Client Name";
		cout << "| " << left << setw(10) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Pin Code";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n_______________________________________________________________________________________________________\n";


		if (vclient.size() == 0)
			cout << "\t\t\t\tNo clients available in the system! ";
		else
		{
			for (clsBankClient& C : vclient)
			{
				PrintClientRecordLine(C);
				cout << endl;
			}
		}
		cout << "_______________________________________________________________________________________________________\n";


	}


};

