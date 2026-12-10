#pragma once
#include<iostream>
#include"clsScreen.h"
#include<iomanip>
#include"clsListCurrenciesScreen.h"
#include"clsUpdateRate.h"
#include"clsCurrencyClaculatorScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsMainScreen.h"
#include"clsInputValidate.h"
using namespace std;
class clsCurrencyExchange:protected clsScreen
{
    enum enCurrencyMenuOptions {
        eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3,
        eCurrencyCalculator = 4, eMainMenu = 5
    };

    static void _GoBackToCurrencyMenue()
    {
        system("cls");
        ShowCurrencyExchangeScreen();
    }
    static void showListCurrencyScreen()
    {
        clsListCurrenciesScreen::ShowCurrenciesList();
        system("pause>0");
    }
    static void ShowFindCurrencyScreen()
    {
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
        system("pause>0");
    }
    static void ShowUpdateRateScreen()
    {
        clsUpdateRate::ShowUpdateRateScreen();
        system("pause>0");
    }
    static void ShowCurrencyCalculatorScreen()
    {
        clsCurrencyClaculatorScreen::showCurrencyCalculatorScreen();
        system("pause>0");
    }
    static short _ReadCurrencyMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        short Choice = clsInputValidate::ReadNumberBetween<int>(1, 10, "Enter Number between 1 to 10? ");
        return Choice;
    }
    static void _PerformMainMenueOptions(enCurrencyMenuOptions option)
    {
        switch (option)
        {
        case enCurrencyMenuOptions::eListCurrencies:
            system("cls");
            showListCurrencyScreen();
            _GoBackToCurrencyMenue();
            break;
        case enCurrencyMenuOptions::eFindCurrency:
            system("cls");
            ShowFindCurrencyScreen();
            _GoBackToCurrencyMenue();
            break;
        case enCurrencyMenuOptions::eUpdateRate:
            system("cls");
             ShowUpdateRateScreen();
            _GoBackToCurrencyMenue();
            break;
        case enCurrencyMenuOptions::eCurrencyCalculator:
            system("cls");
             ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyMenue();
            break;
        case enCurrencyMenuOptions::eMainMenu:
            system("cls");
            break;

        }
    }


public:
	static void ShowCurrencyExchangeScreen()
	{
        
            system("cls");
            _DrawScreenHeader("\t\tcurrency exchange Screen");

            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t\t\tcurrency Menue\n";
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t[1] Show Currencies.\n";
            cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
            cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
            cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
            cout << setw(37) << left << "" << "\t[5] Main menue.\n";
         
            cout << setw(37) << left << "" << "===========================================\n";
            _PerformMainMenueOptions((enCurrencyMenuOptions)_ReadCurrencyMenueOption());


        }
	
};

