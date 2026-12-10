#pragma once
#include<iostream>
#include<iomanip>
#include"clsScreen.h"
#include"clsListUsers.h"
#include"clsAddNewUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsFindUserScreen.h"
#include"clsInputValidate.h"

using namespace std;
class clsManageUserScreen:clsScreen
{
private:
    enum enManageUsersOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eMainMenu = 6,
    };

    static void _GoBackToMainMenue()
    {
        system("cls");
        ShowManageUsersMenu();
    }
    static void _ShowAllUsersScreen()
    {
        clsListUsers::ShowUserList();
        system("pause>0");

    }
    static void _ShowAddNewUserScreen()
    {
        clsAddNewUserScreen::ShowAddNewUserScreen();
        system("pause>0");

    }
    static void _ShowDeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
        system("pause>0");

    }
    static void _ShowFindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
        system("pause>0");

    }
    static void _ShowUpdateUserScreen()
    {
        clsUpdateUserScreen::UpdateUser();
        system("pause>0");

    }
    
    static short _ReadMainMenueOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 8]? ";
        short Choice = clsInputValidate::ReadNumberBetween<int>(1, 6, "Enter Number between 1 to 8? ");
        return Choice;
    }
    static void _PerformMainMenueOptions(enManageUsersOptions option)
    {
        switch (option)
        {
        case enManageUsersOptions::eListClients:
            system("cls");
            _ShowAllUsersScreen();
            _GoBackToMainMenue();
            break;
        case enManageUsersOptions::eAddNewClient:
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToMainMenue();
            break;
        case enManageUsersOptions::eDeleteClient:
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToMainMenue();
            break;
        case enManageUsersOptions::eFindClient:
            system("cls");
            _ShowFindUserScreen();
            _GoBackToMainMenue();
            break;
        case enManageUsersOptions::eUpdateClient:
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToMainMenue();
            break;
        case enManageUsersOptions::eMainMenu:

            break;
        

        }
    }

public:
    static void ShowManageUsersMenu()
    {

        

        system("cls");
        _DrawScreenHeader("\t\Manage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\Manage Users Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List User.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformMainMenueOptions((enManageUsersOptions)_ReadMainMenueOption());


    }
};

