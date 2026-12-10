#pragma once
#include<iostream>
#include"clsScreen.h"
#include"clsUser.h"
#include<iomanip>
#include<vector>
using namespace std;
class clsLoginRegistereScreen:protected clsScreen
{
private:
	static void PrintRegistersRecordLine(clsUser::stloginregister registers)
	{
		cout << "| " << left << setw(45) << registers.date;
		cout << "| " << left << setw(25) << registers.username;
		cout << "| " << left << setw(12) << registers.password;
		cout << "| " << left << setw(20) << registers.permission;
		
	}

public:
	static void showloginresgisterscreen()
	{
		vector<clsUser::stloginregister> vloginregisters = clsUser::getregisterslist();
		string title = "\t registers List screen";
		string subtitle = "\t    (" + to_string(vloginregisters.size()) + ") registers(s) \n";

		_DrawScreenHeader(title, subtitle);

		cout << "\n\t\t\t\t\tClient List( " << vloginregisters.size() << ") Client(s)\n\n";
		cout << "_______________________________________________________________________________________________________\n";
		cout << "| " << left << setw(45) << "Date/Time";
		cout << "| " << left << setw(25) << "UserName";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(10) << "Permission";
		cout << "\n_______________________________________________________________________________________________________\n";
		for (clsUser::stloginregister& L : vloginregisters)
		{
			PrintRegistersRecordLine(L);
			cout << endl;
		}
		cout << "\n_______________________________________________________________________________________________________\n";


	}
};

