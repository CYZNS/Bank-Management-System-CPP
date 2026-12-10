#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsScreen.h"
#include"clsInputValidate.h"
#include"clsMainScreen.h"
#include"Global.h"

using namespace std;
class clsLoginScreen:protected clsScreen
{
private:
	 
	static bool _Login()
	{
		bool loginfailed = false;
		short _logincounter = 3;

		string username, password;
		do
		{
			if (loginfailed)
			{
				_logincounter--;
				cout << "\n invalid username/password!\n\n";
				cout << "you have " << _logincounter << "trials left!\n";
			}

			
			cout << "Enter User Name? \n";
			username = clsInputValidate::ReadString();
			cout << "Enter password?:\n";
			cin >> password;
			currentuser = clsUser::Find(username, password);
			loginfailed = currentuser.IsEmpty();


		} while (loginfailed&&_logincounter>1);	
		if (_logincounter == 1)
		{
			cout << "you are locked after 3 trials!";
			return false;
		}
			currentuser.registerLogin();
			clsMainScreen::ShowMainMenue();
			return true;
		
		
		 
	}

public:
	
	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("Login Screen");
		return _Login();

	}
};

