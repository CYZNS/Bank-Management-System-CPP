#pragma once
#include<iostream>
#include<string>
#include"clsInputValidate.h"
#include"clsCurrency.h"
#include"clsScreen.h"
using namespace std;

class clsCurrencyClaculatorScreen: protected clsScreen
{
	static void _PrintCurrency(clsCurrency currency,string title)
	{
		cout << "\n"<<title<<"\n";
		cout << "\n___________________";
		cout << "\nCountry   : " << currency.Country();
		cout << "\nCode   : " << currency.CurrencyCode();
		cout << "\nName   : " << currency.CurrencyName();
		cout << "\nRate       : " << currency.Rate();
		cout << "\n___________________\n";

	}
	static clsCurrency _ReadCountryCode(string message)
	{
		
		string countrycode;
		cout << message << endl;

		countrycode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(countrycode))
		{
			cout << "currency not found , enter a valid country: \n\n";

			countrycode = clsInputValidate::ReadString();

		}
		clsCurrency currency = clsCurrency::FindByCode(countrycode);
		return currency;
	}
	static float _ReadAmount()
	{
		short amounttoexchange = 0;
		cout << "Enter Amount To Exchange : ";
		amounttoexchange = clsInputValidate::ReadNumber<int>();
		return amounttoexchange;
	}
	static void _PrintCalculationResults(float amount,clsCurrency currency1 , clsCurrency currency2)
	{
		_PrintCurrency(currency1, "convert from:");
		float amountInUsD = currency1.ConvertToUSD(amount);
		cout << amount << " " << currency1.CurrencyCode() << " = " << amountInUsD << " USD \n";

		if (currency2.CurrencyCode() != "USD")
		{
			cout << "converting from USD to :\n";
			_PrintCurrency(currency2, "to: ");
			float amountincurrency2 = currency1.convertToanotherCurrency(amount, currency2);

			cout << amount << " " << currency1.CurrencyCode() << 
				" = " << amountincurrency2 <<currency2.CurrencyCode() << "\n";

		}
	}
public:
	static void showCurrencyCalculatorScreen()
	{

		char choice = 'n';
		system("cls");
		_DrawScreenHeader("Currency Calculator Screen");
		do
		{
			short amounttoexchange = 0;
			clsCurrency currencyFrom = _ReadCountryCode("\nplease enter Currency1 Code: ");

			clsCurrency Currencyto = _ReadCountryCode("\nplease enter Currency2 Code:");

			amounttoexchange = _ReadAmount();
			_PrintCalculationResults(amounttoexchange, currencyFrom, Currencyto);
			
			cout << "\ndo you want to perform another calculation? y/n";
			cin >> choice;
		} while (tolower(choice) == 'y');
		

	}

};

