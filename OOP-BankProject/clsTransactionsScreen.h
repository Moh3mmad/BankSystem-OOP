#pragma once
#include<iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

class clsTransactionsScreen : protected clsScreen
{
	
	enum enTransactionsMenuOption {
		enDeposit = 1 , enWithdraw=2 , enShowTotalBalances=3 , enTransfer=4,enTransferLogScreen=5 , enShowMainMenu=6
	};

	static short _ReadTransactionsMenu()
	{
		cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
		short choice = clsInputValidate::ReadShortNumberBetween(1, 6,"Enter Number between 1 to 6? ");
		return choice;
	}

	static void _GoBackToTransactionMenu()
	{
		cout << setw(37) << left << "" << "\n\tPress any key to go back to Transaction Menue...\n";
		system("pause>0");
		ShowTransactionsMenu();
	}

	static void _ShowDepositScreen()
	{
	//	cout <<"\n Deposit Screen Will Be Here ..";
		clsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen()
	{
		//cout << "\n Withdraw Screen Will Be Here ..";
		clsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalancesScreen()
	{
		//cout << "\n TotalBalances Screen Will Be Here ..";
		clsTotalBalancesScreen::ShowTotalBalances();
	}

	static void _ShowTransferScreen()
	{
		clsTransferScreen::ShowTransferScreen();
	}


	static void _ShowTransferLogScreen()
	{
		clsTransferLogScreen::ShowTransferLogScreen();
	}

	static void _PerformTransactionsMenueOption(enTransactionsMenuOption TransactionsMenueOption)
	{
		switch (TransactionsMenueOption)
		{

		case enTransactionsMenuOption::enDeposit:
		{
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMenu();
			break;
		}

		case enTransactionsMenuOption::enWithdraw:
		{
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenu();
			break;
		}

		case enTransactionsMenuOption::enShowTotalBalances:
		{
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMenu();
			break;
		}

		case enTransactionsMenuOption::enTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenu();
			break;
		}

		case enTransactionsMenuOption::enTransferLogScreen:
		{
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionMenu();
			break;
		}

		case enTransactionsMenuOption::enShowMainMenu:
		{
			// do nothing here the main screen will handle :-)
		}


		}

	}

public:

	static void ShowTransactionsMenu()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
		{
			return;// this will exit the function and it will not continue
		}


		system("cls");
		_DrawScreenHeader("\t\tTransactions Screen");

		cout << setw(37) << left << "" << "=====================================================\n";
		cout << setw(37) << left << "" << "\t\t\tTransactions Menue\n";
		cout << setw(37) << left << "" << "=====================================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit.\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
		cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
		cout << setw(37) << left << "" << "\t[4] Transfer.\n";
		cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
		_PerformTransactionsMenueOption( (enTransactionsMenuOption)_ReadTransactionsMenu());
	}

};

