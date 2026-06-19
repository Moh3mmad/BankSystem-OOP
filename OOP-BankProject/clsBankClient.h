#pragma once
#include<iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h";
#include "clsPerson.h";
#include "clsDate.h"

// this class represent Bank Client
using namespace std;

class clsBankClient : public clsPerson
{
private:
	enum enMode { EmptyMode=0 , UpdateMode=1 , AddNewMode=2};
	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
	bool _MarkDelete = false;


	struct stTrnsferLogRecord;

	static stTrnsferLogRecord _ConvertTrasferLogLineToRecord(string Line,string Seperator="#//#")
	{

		stTrnsferLogRecord TransferLog;

		vector <string> v = clsString::Split(Line, Seperator);

		TransferLog.DateTime = v[0];
		TransferLog.SourceAccountNumber = v[1];
		TransferLog.DestinationAccountNumber = v[2];
		TransferLog.Amount =stof(v[3]);
		TransferLog.srcBalanceAfter = stof(v[4]);
		TransferLog.destBalanceAfter = stof(v[5]);
		TransferLog.UserName = v[6];

		return TransferLog;

	}


	string _PrepareTransferLogRecord( float Amount, clsBankClient &DestinationClient,string UserName,string Seperator = "#//#")
	{
		string Line;
		Line += clsDate::GetSystemDateTimeString() + Seperator;
		Line += AccountNumber() + Seperator; // im stop at the current object
		Line += DestinationClient.AccountNumber() + Seperator;
		Line += to_string(Amount) + Seperator;
		Line += to_string(AccountBalance) + Seperator;
		Line += to_string(DestinationClient.AccountBalance) + Seperator;
		Line += UserName;

		return Line;
	}

	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
	{

		string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}


	static clsBankClient _ConvertLinetoClientObject(string Line,string seperator="#//#")
	{
		vector <string> vClient;
		vClient = clsString::Split(Line, seperator);

		return clsBankClient(enMode::UpdateMode, vClient[0], vClient[1], vClient[2],
			vClient[3], vClient[4], vClient[5],stof(vClient[6]));
	}

	static string _ConvertClientObjectToLine(clsBankClient Client, string seperator = "#//#")
	{
		string stClientRecord = "";
		stClientRecord += Client.FirstName + seperator;
		stClientRecord += Client.LastName + seperator;
		stClientRecord += Client.Email + seperator;
		stClientRecord += Client.Phone + seperator;
		stClientRecord += Client.AccountNumber() + seperator;
		stClientRecord += Client.PinCode + seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	static vector<clsBankClient> _LoadClientsDataFromFile()
	{
		vector <clsBankClient>vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				vClient.push_back(Client);
			}
			MyFile.close();
		}
		return vClient;
	}

	static void _SaveClientDataToFile(vector <clsBankClient> vClient)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrie

		string DataLine="";
		if (MyFile.is_open())
		{
			for (clsBankClient& C : vClient)
			{
				if (C._MarkDelete == false)
				{
					//we only write records that are not marked for delete.
					DataLine = _ConvertClientObjectToLine(C);
					MyFile << DataLine << endl;

				}
		
			}
			MyFile.close();
		}
	}

	void _Update()
	{
		vector <clsBankClient> _vClient;
		_vClient = _LoadClientsDataFromFile();
	
		for (clsBankClient& C : _vClient)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this; 
				break;
			}
		}

		_SaveClientDataToFile(_vClient);
	}

	void _AddDataLineToFile(string DataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{
			MyFile << DataLine << endl;

			MyFile.close();
		}
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

public:

	struct stTrnsferLogRecord
	{
		string DateTime;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float srcBalanceAfter;
		float destBalanceAfter;
		string UserName;

	};


	clsBankClient(enMode Mode, string FirstName, string LastName,string Email,
		string Phone, string AccountNumber, string PinCode, float AccountBalance) 
		: clsPerson(FirstName,LastName,Email,Phone)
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

	//Read Only Property
	string AccountNumber()
	{
		return _AccountNumber;
	}

	void setPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = setPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;
	//No UI Related Buisness Part
	//void Print()
	//{
	//	cout << "\nClient Card:";

	//	cout << "\n-----------------------------------------";
	//	cout << "\nFirstName   :" << FirstName;
	//	cout << "\nLastName    :" << LastName;
	//	cout << "\nFullName    :" << FullName();
	//	cout << "\nEmail       :" << Email;
	//	cout << "\nPhone       :" << Phone;
	//	cout << "\nAcc. Number :" << _AccountNumber;
	//	cout << "\nPassword    :" << _PinCode;
	//	cout << "\nBalance     :" << _AccountBalance;
	//	cout << "\n-----------------------------------------\n";
	//}

	static clsBankClient Find(string AccountNumber)
	{
		// ÈÇáäåÇíÉ ÇäÇ ÈÏí ÇÑÌÚ ÇæÈÌíßÊ Úáì ÇáãÇíä ÝäßÔä ãä äæÚ Úãíá ÇáÈäß
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				 clsBankClient Client = _ConvertLinetoClientObject(Line);
				 if (Client.AccountNumber() == AccountNumber)
				 {
					 MyFile.close();
					 return Client; // to object at main wich its type clsBankClient
				 }
				 vClients.push_back(Client);
			}

			MyFile.close();
		}

		return _GetEmptyClientObject(); //if Client not found return empty object
	}

	static clsBankClient Find(string AccountNumber,string PinCode)
	{
		vector <clsBankClient> vClients;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLinetoClientObject(Line);
				if (Client.AccountNumber() == AccountNumber && Client.PinCode==PinCode)
				{
					MyFile.close();
					return Client; // to object at main wich its type clsBankClient
				}
				vClients.push_back(Client);
			}

			MyFile.close();
		}

		return _GetEmptyClientObject(); //if Client not found return empty object
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResult{svFailEmptyObject=0,svSucceeded=1,svFaildAccountNumberExist=3};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{

			return enSaveResult::svFailEmptyObject;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResult::svSucceeded;
			break;
		}
		case enMode::AddNewMode:
		{
			//This will add  new record to file or database
			if (clsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResult::svFaildAccountNumberExist;
			}
			else
			{
				//we need to set the mode to update after add new
				_AddNew();
				_Mode = enMode::AddNewMode;
				return enSaveResult::svSucceeded;
			}
		}
		}
	}

	bool Delete()
	{
		vector <clsBankClient> vClient;
		vClient = _LoadClientsDataFromFile();

		for (clsBankClient& C : vClient)
		{
			if (C.AccountNumber() == _AccountNumber)
			{
				C._MarkDelete = true;
				break;
			}

		}

		_SaveClientDataToFile(vClient);

		*this = _GetEmptyClientObject();

		return true;
	}	

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}
	
	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0.0);
	}

	static double GetTotalBalances()
	{
		double TotalBalances = 0;

		vector <clsBankClient>vClient = GetClientsList();//_LoadClientsDataFromFile(); 
		for (clsBankClient& C : vClient)
		{
			TotalBalances += C.AccountBalance;

		}
		return TotalBalances;
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}
	
	bool Withdraw(double Amount)
	{
		if (Amount > _AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
		}
	}

	
	// not needing here to initilize source object because when creating object at outing this class its represent the current or source so the remainder is destination object for greater clarification -> (Clien1t.Transfer(Amount,Client2))
	bool Transfer(float Amount, clsBankClient& DestinationClient, string UserName)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}

		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestinationClient, UserName);

		return true;
	}

	static vector <stTrnsferLogRecord> GetTransferLogList()
	{
		vector <stTrnsferLogRecord> vTransferLog;

		fstream MyFile;

		MyFile.open("TransferLog.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			stTrnsferLogRecord TransferLogg;
			while (getline(MyFile, Line))
			{

				TransferLogg = _ConvertTrasferLogLineToRecord(Line);
				vTransferLog.push_back(TransferLogg);
			}
			MyFile.close();
		}
		return vTransferLog;
	}

};

