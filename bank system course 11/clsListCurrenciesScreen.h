#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include<iomanip>

using namespace std;

class clsListCurrenciesScreen:protected clsScreen
{


	static void PrintCurrencyRecordLine(clsCurrency Currency)
	{
		cout << "| " << left << setw(30) << Currency.Country();
		cout << "| " << left << setw(25) << Currency.CurrencyCode();
		cout << "| " << left << setw(15) << Currency.CurrencyName();
		cout << "| " << left << setw(25) << Currency.Rate();

	}
public:
	static void ShowCurrenciesList()
	{
		vector<clsCurrency> vcurrency = clsCurrency::GetCurrencyList();

		string title = "\t Currency List screen";
		string subtitle = "\t    (" + to_string(vcurrency.size()) + ") currencies(s) \n";

		_DrawScreenHeader(title, subtitle);

		cout << "\n\t\t\t\t\tcurrency List( " << vcurrency.size() << ") Client(s)\n\n";
		cout << "_______________________________________________________________________________________________________\n";
		cout << "| " << left << setw(30) << "Country";
		cout << "| " << left << setw(10) << "Code";
		cout << "| " << left << setw(45) << "Name";
		cout << "| " << left << setw(25) << "Rate/(1&)";
		cout << "\n_______________________________________________________________________________________________________\n";


		if (vcurrency.size() == 0)
			cout << "\t\t\t\tNo currencies available in the system! ";
		else
		{
			for (clsCurrency& C : vcurrency)
			{
				PrintCurrencyRecordLine(C);
				cout << endl;
			}
		}
		cout << "_______________________________________________________________________________________________________\n";


	}

	
};

