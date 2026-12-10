#pragma once
#include<vector>
#include<iomanip>
#include"clsBankClient.h"
#include"clsScreen.h"
#include<string>
#include"clsUtil.h"
class clsTotalBalancesScreen:protected clsScreen
{
private:
	static void PrintClientRecordBalanceLine(clsBankClient Client)
	{
		cout << "| " << left << setw(15) << Client.AccountNumber();
		cout << "| " << left << setw(40) << Client.FullName();
		cout << "| " << left << setw(12) << Client.AccountBalance;

	}
public:
	static void showtotalbalances()
	{
		

		vector<clsBankClient> vclient = clsBankClient::GetClientsList();
		string title = "\t balances list screen";
		string subtitle = "\t    (" + to_string(vclient.size()) + ") Client(s) \n";
		_DrawScreenHeader(title, subtitle);
		cout << "____________________________________________________________________________________________________________________\n";
		cout << "| " << left << setw(15) << "Account number";
		cout << "| " << left << setw(40) << "Client Name";
		cout << "| " << left << setw(12) << "Balance";
		cout << "\n__________________________________________________________________________________________________________________\n";
		double totalbalances = clsBankClient::GetTotalBalances();

		if (vclient.size() == 0)
			cout << "\t\t\t\tNo clients available in the system! ";
		else
		{
			for (clsBankClient& C : vclient)
			{
				PrintClientRecordBalanceLine(C);
				cout << endl;
			}
		}
		cout << "_______________________________________________________________________________________________________\n";
		cout << "\t\t\t\t\t Total Balances = " << totalbalances << endl;
		cout << "\t\t\t\t\t ( " << clsUtil::NumberToText(totalbalances) << endl;

	}
};

