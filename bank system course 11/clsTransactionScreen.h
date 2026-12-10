#pragma once
#include"clsInputValidate.h"
#include<iomanip>
#include"clsDepositScreen.h"
#include"clsWithdrawScreen.h"
#include"clsDate.h"
#include"Global.h"
#include"clsTotalBalancesScreen.h"
#include"clsScreen.h"
#include"clsTransferScreen.h"
#include"TransferLogScreen.h"
#include<iostream>

using namespace std;
class clsTransactionScreen:protected clsScreen
{
private:
    enum enTransactionMenueOptions {
        eDeposit = 1, eWithdraw = 2, eTotalbalances = 3,
       eTransfers = 4, etransferlog=5,eMainmenue = 6
    };
    static void _GoBackToTransactionMenue()
    {
        system("cls");
        ShowTransactionMenu();
    }
    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
        system("pause>0");
    }
    static void _ShowWithdrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
        system("pause>0");

    }
    static void _ShowTotalBalances()
    {
        clsTotalBalancesScreen::showtotalbalances();
        system("pause>0");

    }
    static void _showTransferScreen()
    {
        clsTransferScreen::showTransferscreen();
        system("pause>0");
    }
    static void _showtransferlogScreen()
    {
        TransferLogScreen::showTransferLogScreen();
        system("pause>0");
    }
    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadNumberBetween<int>(1, 6, "Enter Number between 1 to 6? ");
        return Choice;
    }
    static void _PerformTransactionMenueOptions(enTransactionMenueOptions option)
    {
        switch (option)
        {
        case enTransactionMenueOptions::eDeposit:
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionMenue();
            break;
        case enTransactionMenueOptions::eWithdraw:
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionMenue();
            break;
        case enTransactionMenueOptions::eTotalbalances:
            system("cls");
            _ShowTotalBalances();
           _GoBackToTransactionMenue();
            break;
        case enTransactionMenueOptions::eTransfers:
            system("cls");
            _showTransferScreen();
            _GoBackToTransactionMenue();
            break;
        case enTransactionMenueOptions::etransferlog:
            system("cls");
            _showtransferlogScreen();
            _GoBackToTransactionMenue();
            break;
        case enTransactionMenueOptions::eMainmenue:
            system("cls");
            cout << "going back to main menue...";
            break;
        
        }
    }   

public:
    static void ShowTransactionMenu()
    {
       
        system("cls");
        _DrawScreenHeader("\t\tTransactions Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] transferlog.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformTransactionMenueOptions((enTransactionMenueOptions)_ReadMainMenueOption());
    }
};

