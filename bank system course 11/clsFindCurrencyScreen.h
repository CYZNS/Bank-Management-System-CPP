#pragma once
#include<iostream>
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
using namespace std;
class clsFindCurrencyScreen:protected clsScreen
{

	static void _PrintCurrency(clsCurrency currency)
	{
		cout << "\ncurrency Card:";
		cout << "\n___________________";
		cout << "\nCountry   : " << currency.Country();
		cout << "\nCode   : " << currency.CurrencyCode();
		cout << "\nName   : " << currency.CurrencyName();
		cout << "\nRate       : " << currency.Rate();
		cout << "\n___________________\n";


	}

public:
	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("FIND CURRENCY SCREEN");
		
		short choice = 0;
		string codecountr = "";
		cout << "Find BY : [1] Code or  [2] Country ?";
		choice = clsInputValidate::ReadNumberBetween<int>(1, 2);
		if (choice == 1)
		{
			cout << "please enter country code: \n";
		 codecountr = clsInputValidate::ReadString() ;
		 clsCurrency currency1 = clsCurrency::FindByCode(codecountr);
		 if (currency1.IsEmpty())
		 {
			 cout << "currency not found!\n";
		 }
		 else
		 {
			 _PrintCurrency(currency1);
		 }
		}
		else
		{
			cout << "please enter currency country: \n";
			codecountr = clsInputValidate::ReadString();
			clsCurrency currency1 = clsCurrency::FindByName(codecountr);
			if (currency1.IsEmpty())
			{
				cout << "currency not found!\n";
			}
			else
			{
				_PrintCurrency(currency1);
			}
		}
		
	}
};

