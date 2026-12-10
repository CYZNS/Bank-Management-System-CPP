#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsScreen.h"
#include<string>
#include<vector>
#include<iomanip>
class clsListUsers:protected clsScreen
{
private:

	static void PrintClientRecordLine(clsUser User)
	{
		cout << "| " << left << setw(15) << User.UserName;
		cout << "| " << left << setw(20) << User.FullName();
		cout << "| " << left << setw(10) << User.Phone;
		cout << "| " << left << setw(20) << User.Email;
		cout << "| " << left << setw(10) << User.Password;
		cout << "| " << left << setw(12) << User.Permission;

	}
public:


	static void ShowUserList()
	{

		vector<clsUser> vclient = clsUser::GetClientsList();

		string title = "\t User List screen";
		string subtitle = "\t    (" + to_string(vclient.size()) + ") Users(s) \n";

		_DrawScreenHeader(title, subtitle);


		cout << "\n\t\t\t\t\tClient List( " << vclient.size() << ") Users(s)\n\n";
		cout << "_______________________________________________________________________________________________________\n";
		cout << "| " << left << setw(15) << "Username";
		cout << "| " << left << setw(20) << " Name";
		cout << "| " << left << setw(10) << "Phone";
		cout << "| " << left << setw(20) << "Email";
		cout << "| " << left << setw(10) << "Password";
		cout << "| " << left << setw(12) << "permission";
		cout << "\n_______________________________________________________________________________________________________\n";


		if (vclient.size() == 0)
			cout << "\t\t\t\tNo Users available in the system! ";
		else
		{
			for (clsUser& C : vclient)
			{
				PrintClientRecordLine(C);
				cout << endl;
			}
		}
		cout << "_______________________________________________________________________________________________________\n";


	}

};

