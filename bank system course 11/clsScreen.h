#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsDate.h"
#include"Global.h"

using namespace std;
class clsScreen
{
protected:
	static void _DrawScreenHeader(string Title, string subtitle="")
	{
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (subtitle != "")
        {
            cout << "\n\t\t\t\t\t  " << subtitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        cout << "\n\n\t\t\t\t\t" << "user:" <<currentuser.UserName << endl;
        cout << "\n\t\t\t\t\t" << "Date:"<< clsDate::DateToString(clsDate()) << endl;
        cout << "\n\t\t\t\t\t______________________________________\n\n";

	}
   
    static bool HasAccess(clsUser::enPermissions permission)
    {
        if (!currentuser.checkaccesspermission(permission))
        {
            system("cls");
            cout << "access denied please call the admin\n";
            system("pause>0");
            return false;
        }
        else
            return true;

    }
    
    
};

