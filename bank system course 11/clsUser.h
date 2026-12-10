#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include"clsUtil.h"
#include<string>

#include"clsDate.h"

#include"clsPerson.h"
#include"clsString.h"



class clsUser: public clsPerson
{
private:
	enum enMode {EmptyMode = 1,UpdateMode =2, AddNewMode =3};
	enMode _Mode;
	string _username;
	string _password;
	int _permission;
	bool _markedfordelete = false;
	
	struct stloginregister;
	static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#")
	{
		vector<string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsUser(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
			vClientData[3], vClientData[4], clsUtil::DecryptPassword(vClientData[5]), stoi(vClientData[6]));

	} 
	
	static string _ConvertUserObjectToLine(clsUser Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.UserName + Seperator;
		stClientRecord += clsUtil::EncryptPassword(Client.Password) + Seperator;
		stClientRecord += to_string(Client.Permission);

		return stClientRecord;

	}
	 string convertuserloggedintoline(string seperator="#//#")
	{
		string dataline="";

		dataline += clsDate::getSystemDateTimeString()+seperator;
		dataline += UserName + seperator;
		dataline += clsUtil::EncryptPassword(Password) + seperator;
		dataline += to_string(Permission); // this is the get method but with declspec
		return dataline;

	}
	 static  stloginregister convertRegistersLinetoObject(string line,string seperator = "#//#")
	 {
		 stloginregister registers;
		 vector<string> vregisters = clsString::Split(line,seperator);
		 registers.date = vregisters[0];
		 registers.username = vregisters[1];
		 registers.password = clsUtil::DecryptPassword(vregisters[2]);
		 registers.permission = stoi(vregisters[3]);
		 return registers;
	 }
	static  vector <clsUser> _LoadUsersDataFromFile()
	{

		vector <clsUser> vusers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsUser Client = _ConvertLinetoUserObject(Line);

				vusers.push_back(Client);
			}

			MyFile.close();

		}

		return vusers;

	}
	static vector<stloginregister> loadregistersfromfile()
	{
		vector<stloginregister> vregisters;
		fstream myfile;
		myfile.open("LoginRegister.txt", ios::in);
		if (myfile.is_open())
		{
			string line;
			stloginregister registers;
			while (getline(myfile, line))
			{
				registers = convertRegistersLinetoObject(line);
				vregisters.push_back(registers);

			}
			myfile.close();
		}
		return vregisters;
	}
	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static void _SaveCleintsDataToFile(vector <clsUser> vClients)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::out); //overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsUser& C : vClients)
			{
				if (C.MarkedForDelete() == false)
				{
					DataLine = _ConvertUserObjectToLine(C);
					MyFile << DataLine << endl;
				}

			}

			MyFile.close();

		}

	}
	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}
	void _Update()
	{
		vector <clsUser> _vusers;
		_vusers = _LoadUsersDataFromFile();

		for (clsUser& C : _vusers)
		{
			if (C.UserName == UserName)
			{
				C = *this;
				break;
			}

		}

		_SaveCleintsDataToFile(_vusers);

	}
	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}
	
public:
	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32,
		pManageUsers = 64,pLoginRegister =128,pCurrencyExchange=256
	};
	struct stloginregister
	{
		string date;
		string username;
		string password;
		int permission;
	};
	clsUser(enMode mode, string firstname, string lastname, string email, string phone, string username
		, string password, int permission) :clsPerson(firstname, lastname, email, phone)
	{
		_Mode = mode;
		_username = username;
		_password = password;
		_permission = permission;
	}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	bool MarkedForDelete()
	{
		
		return _markedfordelete;
	}

	void setUsername(string username)
	{
		_username = username;
	}
	string getUserName()
	{
		return _username;
	}
	__declspec(property(get = getUserName, put = setUsername)) string UserName;

	void setpassword(string password)
	{
		_password = password;
	}
	string getpassword()
	{
		return _password;
	}
	__declspec(property(get = getpassword, put = setpassword)) string Password;

	void setpermission(int permission)
	{
		_permission = permission;
	}
	int getpermission()
	{
		return _permission;
	}
	__declspec(property(get = getpermission, put = setpermission)) int Permission;


	static clsUser Find(string UserName)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.UserName == UserName)
				{
					MyFile.close();
					return User;
				}

			}

			MyFile.close();

		}

		return _GetEmptyUserObject();
	}
	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLinetoUserObject(Line);
				if (User.UserName == UserName && User.Password == Password)
				{
					MyFile.close();
					return User;
				}

			}

			MyFile.close();

		}
		return _GetEmptyUserObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;

			}
		}

		case enMode::UpdateMode:
		{

			_Update();

			return enSaveResults::svSucceeded;

			break;
		}
		case enMode::AddNewMode:
		{
			if (clsUser::IsUserExist(UserName))
			{
				return enSaveResults::svFaildUserExists;
			}
			else
			{
				_AddNew();

				enMode::UpdateMode;
				return enSaveResults::svSucceeded;
			}
		}
		}


	}
	static bool IsUserExist(string UserName)
	{

		clsUser User1 = Find(UserName);
		return (!User1.IsEmpty());
	}

	bool Delete()
	{
		vector<clsUser> vuser;
		vuser = _LoadUsersDataFromFile();

		for (clsUser& C : vuser)
		{
			if (C.UserName == UserName)
			{
				C._markedfordelete = true;
				break;
			}


		}
		_SaveCleintsDataToFile(vuser);
		*this = _GetEmptyUserObject();

		return true;
	}
	
	static vector<clsUser> GetClientsList()
	{
		return _LoadUsersDataFromFile();
	}
	static vector<stloginregister> getregisterslist()
	{
		return loadregistersfromfile();
	}

	static clsUser GetAddNewClientObject(string username)
	{
		return clsUser(enMode::AddNewMode, "", "", "", "", username, "", 0);
	}

	bool checkaccesspermission(enPermissions permission)
	{
		if (this->Permission == enPermissions::eAll)
			return true;
		
		if ((permission & this->Permission) == permission)
			return true;
		else
			return false;
	}

	void registerLogin()
	{
		string dataline = convertuserloggedintoline();
		fstream myfile;
		myfile.open("LoginRegister.txt", ios::out | ios::app);
		if (myfile.is_open())
		{
			myfile << dataline << endl;
			myfile.close();
		}
	}
	


};

