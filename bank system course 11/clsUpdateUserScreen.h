#pragma once
#include<iostream>
#include"clsUser.h"
#include"clsInputValidate.h"
#include"clsScreen.h"
using namespace std;
class clsUpdateUserScreen :protected clsScreen
{
private:
	static void _ReadUserInfo(clsUser& User)
	{
		cout << "please enter firstname: ";
		User.FirstName = clsInputValidate::ReadString();
		cout << "please enter lastname: ";
		User.LastName = clsInputValidate::ReadString();
		cout << "please enter email ";
		User.Email = clsInputValidate::ReadString();
		cout << "please enter phone: ";
		User.Phone = clsInputValidate::ReadString();
		cout << "please enter pincode: ";
		User.Password = clsInputValidate::ReadString();
		User.Permission = _ReadPermissionsToSet();

	}
	static void _PrintUser(clsUser client)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << client.FirstName;
		cout << "\nLastName    : " << client.LastName;
		cout << "\nFull Name   : " << client.FullName();
		cout << "\nEmail       : " << client.Email;
		cout << "\nPhone       : " << client.Phone;
		cout << "\nUsername : " << client.UserName;
		cout << "\nPassword    : " << client.Password;
		cout << "\permission     : " << client.Permission;
		cout << "\n___________________\n";


	}
	static int _ReadPermissionsToSet()
	{

		int Permissions = 0;
		char Answer = 'n';


		cout << "\nDo you want to give full access? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{


			Permissions += clsUser::enPermissions::pListClients;
		}

		cout << "\nAdd New Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pAddNewClient;
		}

		cout << "\nDelete Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pDeleteClient;
		}

		cout << "\nUpdate Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pUpdateClients;
		}

		cout << "\nFind Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pFindClient;
		}

		cout << "\nTransactions? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pTranactions;
		}

		cout << "\nManage Users? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pManageUsers;
		}
		cout << "\Register Screen? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += clsUser::enPermissions::pLoginRegister;
		}
		return Permissions;

	}
public:
	static void UpdateUser()
	{
		_DrawScreenHeader("\t Add New Client Screen");

		string accountnumber = "";

		cout << "please enter client accountnumber: ";
		accountnumber = clsInputValidate::ReadString();
		while (!clsUser::IsUserExist(accountnumber))
		{
			cout << "\n account number not found , choose another one: ";
			accountnumber = clsInputValidate::ReadString();
		}

		clsUser User1 = clsUser::Find(accountnumber);
		_PrintUser(User1);

		cout << "\n\n updating User info... ";
		cout << "\n___________________________________\n";
		_ReadUserInfo(User1);

		clsUser::enSaveResults saveresults;
		saveresults = User1.Save();
		switch (saveresults)
		{
		case clsUser::enSaveResults::svSucceeded:
		{


			cout << "User updated successfuly!";
			_PrintUser(User1);
			break;
		}
		case clsUser::enSaveResults::svFaildEmptyObject:
		{


			cout << "\n error account was not saved because it is empty";
			break;
		}

		}


	}

};

