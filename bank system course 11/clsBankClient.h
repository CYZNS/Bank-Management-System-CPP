
   #pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
#include"Global.h"

using namespace std;
class clsBankClient : public clsPerson
{
private:
    struct sttransfers;

    enum enMode { EmptyMode = 0, UpdateMode = 1 ,NewMode = 2};

    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData;
        vClientData = clsString::Split(Line, Seperator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2],
            vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));

    }
 
    static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance);
        
        return stClientRecord;

    }
     string _ConverDataToLine( clsBankClient destination,float amount, string seperator = "#//#")
    {
        string line = "";
        line += clsDate::getSystemDateTimeString()+seperator;
        line += AccountNumber() + seperator;
        line += destination.AccountNumber() + seperator;
        line += to_string(amount) + seperator;
        line += to_string(AccountBalance) + seperator;
        line += to_string(destination.AccountBalance) + seperator;
        line += currentuser.UserName;
        return line;
    }
     static sttransfers convertTransLogLineToObject(string line,string seperator="#//#")
     {
         sttransfers stransfers;
         vector<string> vtransfers = clsString::Split(line,seperator);
         stransfers.date = vtransfers[0];
         stransfers.accountnumber1 = vtransfers[1];
         stransfers.accountnumber2 = vtransfers[2];
         stransfers.amount = stod(vtransfers[3]);
         stransfers.accountbalance1 = stod(vtransfers[4]);
         stransfers.accountbalance2 = stod(vtransfers[5]);
         stransfers.user = vtransfers[6];
         return stransfers;

     }
    static  vector <clsBankClient> _LoadClientsDataFromFile()
    {

        vector <clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {

            string Line;


            while (getline(MyFile, Line))
            {

                clsBankClient Client = _ConvertLinetoClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();

        }

        return vClients;

    }
    static vector< sttransfers> getTransferLogList()
    {
        vector< sttransfers> vtransfers;
        sttransfers stransfers;
        fstream myfile;
        myfile.open("TransferLog.txt", ios::in);
        if (myfile.is_open())
        {
            string line;
            while (getline(myfile, line))
            {
                stransfers = convertTransLogLineToObject(line);
                vtransfers.push_back(stransfers);
            }
            myfile.close();
        }
        return vtransfers;
    }
    //static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
    //{

    //    fstream MyFile;
    //    MyFile.open("Clients.txt", ios::out); //overwrite

    //    string DataLine;

    //    if (MyFile.is_open())
    //    {

    //        for (clsBankClient &C : vClients)
    //        {
    //            DataLine = _ConverClientObjectToLine(C);
    //            MyFile << DataLine << endl;

    //        }

    //        MyFile.close();

    //    }

    //}

    static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out); //overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            
            for (clsBankClient& C : vClients)
            {
                if (C.MarkedForDelete() == false)
                {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
              
            }

            MyFile.close();

        }

    }

  
    void _AddDataLineToFile(string  stDataLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {

            MyFile << stDataLine << endl;

            MyFile.close();
        }

    }

    void _Update()
    {
        vector <clsBankClient> _vClients;
        _vClients = _LoadClientsDataFromFile();

        for (clsBankClient& C : _vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }

        }

        _SaveCleintsDataToFile(_vClients);

    }
    void _AddNew()
    {
        _AddDataLineToFile(_ConverClientObjectToLine(*this));
    }
   

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
public:
    struct sttransfers
    {
        string date;
        string accountnumber1;
        float accountbalance1;
        string accountnumber2;
        float accountbalance2;
        float amount;
        string user;

    };

    clsBankClient(enMode Mode, string FirstName, string LastName,
        string Email, string Phone, string AccountNumber, string PinCode,
        float AccountBalance) :
        clsPerson(FirstName, LastName, Email, Phone)

    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _AccountBalance = AccountBalance;

    }

    bool IsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool MarkedForDelete()
    {
        return _MarkedForDelete;
    }
    string AccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

    void SetAccountBalance(float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

   static clsBankClient Find(string AccountNumber)
    {
      
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
              
            }

            MyFile.close();

        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {

     

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);//read Mode

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLinetoClientObject(Line);
                if (Client.AccountNumber() == AccountNumber && Client.PinCode == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
              
            }

            MyFile.close();

        }
        return _GetEmptyClientObject();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1,svFailedAccountnumberExists=2 };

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
        case enMode::NewMode:
        {
            if (clsBankClient::IsClientExist(AccountNumber()))
            {
                return enSaveResults::svFailedAccountnumberExists;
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
    bool Delete()
    {
        vector<clsBankClient> vclient;
        vclient = _LoadClientsDataFromFile();

        for (clsBankClient& C : vclient)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C._MarkedForDelete = true;
                break;
            }


        }
        _SaveCleintsDataToFile(vclient);
        *this = _GetEmptyClientObject();

        return true;
    }
    void Deposit(double amount)
    {
        AccountBalance += amount;
        Save();
    }
    bool Withdraw(double amount)
    {
        if (amount > AccountBalance)
        {
            return false;
        }
        else
        {
            AccountBalance -= amount;
            Save();
        }
    }

    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientsDataFromFile();
    }

    static bool IsClientExist(string AccountNumber)
    {

        clsBankClient Client1 = Find(AccountNumber);
        return (!Client1.IsEmpty());
    }
    
    static clsBankClient GetAddNewClientObject(string accountnumber)
    {
        return clsBankClient(enMode::NewMode, "", "", "", "", accountnumber, "",0);
    }
    static double GetTotalBalances()
    {
        double totalbalances=0;
        vector<clsBankClient> vclient = _LoadClientsDataFromFile();
        for (clsBankClient& client : vclient)
        {
            totalbalances += client.AccountBalance;
        }
        return totalbalances;
    }
    bool Transfer(float amount, clsBankClient& destinationtrnas)
    {
        if (amount > AccountBalance)
        {
            return false;
        }

        Withdraw(amount);
        destinationtrnas.Deposit(amount);
        registerTransfers(destinationtrnas, amount);
        return true;
    }

     void registerTransfers(clsBankClient destination,float amount)
    {
        string dataline = _ConverDataToLine(destination,amount);
        fstream myfile;
        myfile.open("TransferLog.txt",ios::out|ios::app);
        if (myfile.is_open())
        {
            myfile << dataline << endl;
            myfile.close();
        }
    }

    
     static vector<sttransfers> gettransferslist()
     {
         return getTransferLogList();
     }

};



    