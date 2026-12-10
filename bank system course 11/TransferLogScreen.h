#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsBankClient.h"
#include<iomanip>

using namespace std;
class TransferLogScreen :protected clsScreen
{

	static void PrintTransfersRecordLine(clsBankClient::sttransfers transfers)
	{
		cout << "| " << left << setw(8) << transfers.date;
		cout << "| " << left << setw(8) << transfers.accountnumber1;
		cout << "| " << left << setw(8) << transfers.accountnumber2;
		cout << "| " << left << setw(8) << transfers.amount;
		cout << "| " << left << setw(10) << transfers.accountbalance1;
		cout << "| " << left << setw(10) << transfers.accountbalance2;
		cout << "| " << left << setw(8) << transfers.user;

	}


public:
	static void showTransferLogScreen()
	{
		vector<clsBankClient::sttransfers> vtransferlog = clsBankClient::gettransferslist();
		string title = "\t transfers List screen";
		string subtitle = "\t    (" + to_string(vtransferlog.size()) + ") transfer(s) \n";
		_DrawScreenHeader(title,subtitle);

		cout << "\n\t\t\t\t\tClient List( " << vtransferlog.size() << ") Client(s)\n\n";
		cout << "_______________________________________________________________________________________________________\n";
		cout << "| " << left << setw(12) << "Date/Time";
		cout << "| " << left << setw(8) << "s.Acct";
		cout << "| " << left << setw(8) << "d.Acct";
		cout << "| " << left << setw(8) << "Amount";
		cout << "| " << left << setw(10) << "S.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(8) << "User";
		cout << "\n_______________________________________________________________________________________________________\n";

		for (clsBankClient::sttransfers & T : vtransferlog)
		{
			PrintTransfersRecordLine(T);
			cout << endl;
		}
		cout << "\n_______________________________________________________________________________________________________\n";

	}
};

