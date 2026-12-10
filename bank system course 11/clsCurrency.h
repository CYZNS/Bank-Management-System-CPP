#pragma once
#include<iostream>
#include<vector>
#include"clsString.h"
#include<fstream>
#include<string>
using namespace std;
class clsCurrency
{
	enum enMode {EmptyMode = 1, UpdateMode =2};
	
	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string> vCurrencydata;
		vCurrencydata = clsString::Split(Line, Seperator);

		return clsCurrency(enMode::UpdateMode, vCurrencydata[0], vCurrencydata[1], vCurrencydata[2]
			, stod(vCurrencydata[3]));

	}
	static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{

		string stCurrencyRecord = "";
		stCurrencyRecord += Currency.Country() + Seperator;
		stCurrencyRecord += Currency.CurrencyCode() + Seperator;
		stCurrencyRecord += Currency.CurrencyName() + Seperator;
		stCurrencyRecord += to_string(Currency.Rate()) + Seperator;
		

		return stCurrencyRecord;

	}
	static  vector <clsCurrency> _LoadCurrencyDataFromFile()
	{

		vector <clsCurrency> vCurrency;

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;

			while (getline(MyFile, Line))
			{

				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

				vCurrency.push_back(Currency);
			}

			MyFile.close();

		}

		return vCurrency;

	}
	static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrency)
	{

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out); //overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsCurrency& C : vCurrency)
			{
					DataLine = _ConverCurrencyObjectToLine(C);
					MyFile << DataLine << endl;
				

			}

			MyFile.close();

		}

	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}

	void _Update()
	{
		vector <clsCurrency> _vCurrencies;
		_vCurrencies = _LoadCurrencyDataFromFile();

		for (clsCurrency& C : _vCurrencies)
		{
			if (C.CurrencyCode() == _CurrencyCode)
			{
				C = *this;
				break;
			}

		}

		_SaveCurrencyDataToFile(_vCurrencies);

	}
public:
	clsCurrency(enMode mode, string country, string currencycode, string currencyname, float rate)
	{
		_Mode = mode;
		_Country = country;
		_CurrencyCode = currencycode;
		_CurrencyName = currencyname;
		_Rate = rate;
	}

	string Country()
	{
		return _Country;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}
	string CurrencyName()
	{
		return _CurrencyName;
	}
	float Rate()
	{
		return _Rate;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	
	static clsCurrency FindByCode(string currencycode)
	{
		currencycode = clsString::UpperAllString(currencycode);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.CurrencyCode()) == currencycode)
				{
					MyFile.close();
					return Currency;
				}

			}

			MyFile.close();

		}
		return _GetEmptyCurrencyObject();
	}
	static clsCurrency FindByName(string country)
	{
		country = clsString::UpperAllString(country);
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.Country()) == country)
				{
					MyFile.close();
					return Currency;
				}

			}

			MyFile.close();

		}
		return _GetEmptyCurrencyObject();
	}
	static bool IsCurrencyExist(string CurrencyCode)
	{

		clsCurrency Currency = FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());

	}
	
	void UpdateRate(float newRate)
	{
		_Rate = newRate;
		_Update();
	}

	static vector<clsCurrency> GetCurrencyList()
	{
		return _LoadCurrencyDataFromFile();
	}

	float ConvertToUSD(float amount)
	{
		return (float)(amount / Rate());
	}
	float convertToanotherCurrency(float amount, clsCurrency currency2)
	{
		float amountInUsd = ConvertToUSD(amount);
		return (float)(amountInUsd * currency2.Rate());
	}
};

