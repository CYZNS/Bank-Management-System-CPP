#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsCurrency.h"
#include"clsInputValidate.h"
#include<string>

using namespace std;

class clsUpdateRate:protected clsScreen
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
	static float _ReadRate()
	{
		float rate = 0;
		cout << "\nEnter the New Rate: ";	
		rate = clsInputValidate::ReadNumber<float>();
		return rate;
	}
public:
	static void ShowUpdateRateScreen()
	{
		_DrawScreenHeader("Update Rate Screen");
		string countrycode="";
		cout << "Enter Country Code: ";
		countrycode = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyExist(countrycode))
		{
			cout << "currency code not found , please enter another one:";
			countrycode = clsInputValidate::ReadString();
		}

		clsCurrency currency = clsCurrency::FindByCode(countrycode);
		_PrintCurrency(currency);
		char choice ='n';
		cout << "Are You sure you want to update the rate of this currency y/n?";
		cin >> choice;
		if (tolower(choice) == 'y')
		{
			
			cout << "\n\nUpdate Currency Rate: \n __________________________\n";
			currency.UpdateRate(_ReadRate());
			cout<< "\n currency rate updated successfuly!\n\n";
			_PrintCurrency(currency);

		}
		else
		{
			cout << "\nthank you...";
		}
	}
};

