
#pragma once
#include<iostream>
#include "clsScreen.h"
#include"clsClientListScreen.h"
#include"clsUser.h"
#include"clsCurrencyExchange.h"

#include"clsAddNewClientScreen.h"
#include"clsDeleteClientScreen.h"
#include"clsUpdateClientScreen.h"
#include"clsFindClientScreen.h"
#include"clsTransactionScreen.h"
#include"clsLoginRegistereScreen.h"
#include"Global.h"
#include"clsManageUserScreen.h"

#include<iomanip>
#include"clsInputValidate.h"
using namespace std;

class clsMainScreen :protected clsScreen
{
private:

    enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, eLoginRegisterScreen = 8,ecurrency = 9 ,eLogOut =10
    };
    bool _isexit=false;
    
    static void _GoBackToMainMenue()
    {
        system("cls");
        ShowMainMenue();
    }
    static void _ShowAllClientsScreen()
    {
        clsClientListScreen::ShowClientList();
        system("pause>0");

    }
    static void _ShowAddNewClientScreen ()
    {
        clsAddNewClientScreen::AddNewClient();
        system("pause>0");

    }
    static void _ShowDeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
        system("pause>0");

    }
    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
        system("pause>0");

    }
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::UpdateClient();
        system("pause>0");

    }
    static void _ShowTransactionsMenueScreen()
    {
        clsTransactionScreen::ShowTransactionMenu();
        system("pause>0");

    }
    static void _ShowManageUserScreen()
    {
        clsManageUserScreen::ShowManageUsersMenu();
        system("pause>0");

    }
    static void showLoginRegisterScreen()
    {
        clsLoginRegistereScreen::showloginresgisterscreen();
        system("pause>0");
    }
    static void _showcurrencyexchangescreen()
    {
        clsCurrencyExchange::ShowCurrencyExchangeScreen();
    }
    static void _LogOut()
    {
        currentuser = clsUser::Find("", "");
    }
    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 10]? ";
        short Choice = clsInputValidate::ReadNumberBetween<int>(1, 10, "Enter Number between 1 to 10? ");
        return Choice;
    }
    static void _PerformMainMenueOptions(enMainMenueOptions option)
    {
        switch (option)
        {
        case enMainMenueOptions::eListClients:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pListClients))
            {
                _ShowAllClientsScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eAddNewClient:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pAddNewClient))
            {
                _ShowAddNewClientScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eDeleteClient:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pDeleteClient))
            {
                _ShowDeleteClientScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eFindClient:
            system("cls");
            if (clsScreen::HasAccess(clsUser::enPermissions::pFindClient))
            {
                _ShowFindClientScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eUpdateClient:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pUpdateClients))
            {
                _ShowUpdateClientScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pTranactions))
            {
                _ShowTransactionsMenueScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eManageUsers:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pManageUsers))
            {
                _ShowManageUserScreen();
            }
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eLoginRegisterScreen:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pLoginRegister))
            {
                showLoginRegisterScreen();
            }
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::ecurrency:
            system("cls");
            if (HasAccess(clsUser::enPermissions::pCurrencyExchange))
            {
                _showcurrencyexchangescreen();
            }
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eLogOut:
            system("cls");
            _LogOut();
            break;
        

        }
    }
    

public : 
 
    
	static void ShowMainMenue()
	{
		system("cls");
		_DrawScreenHeader("\t\tMain Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Registers.\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange.\n";
        cout << setw(37) << left << "" << "\t[10] LogOut.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformMainMenueOptions((enMainMenueOptions)_ReadMainMenueOption());


	}
};

