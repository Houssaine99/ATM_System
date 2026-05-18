#pragma once

#include "clsScreen.h"
#include "clsQuickWithdrawScreen.h"
#include "clsNormalWithdrawScreen.h"
#include "clsDepositScreen.h"
#include "clsCheckBalanceScreen.h"
#include "clsTransferMoneyViaCardlessOperationScreen.h"

class clsMainMenuScreen : protected clsScreen
{
private:

	enum enMainMenuOptions { eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheckBalance = 4, eDepositCardless = 5, eLogout = 6 };

	static short _ReadMainMenuOption()
	{
		short Answer = 0;
		std::cout << std::left << std::setw(30) << "" << "Choose what do you want to do ";
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[1 to 6]") << "? _";
		Answer = clsInputValidate::ReadIntNumberBetween(1, 6, clsUtil::ColorText(clsUtil::RED, "Invalid Choice! Enter number between [1 and 6] _"));

		return Answer;
	}

	static void _GoBackToMainMenu()
	{
		std::cout << "\n\t" << clsUtil::ColorText(clsUtil::LIGHTGREEN, "Press any key to go back to main menu ...\n");

		system("pause>0");
		ShowMainMenuScreen();
	}

	static void _QuickWithdrawScreen()
	{
		clsQuickWithdrawScreen::ShowQuickWithdrawScreen();
	}

	static void _NormalWithdrawScreen()
	{
		clsNormalWithdrawScreen::ShowNormalWithdrawScreen();
	}

	static void _DepositScreen()
	{
		clsDepositScreen::ShowDepositScreen();
	}

	static void _CheckBalanceScreen()
	{
		clsCheckBalanceScreen::ShowCheckBalanceScreen();
	}

	static void _TransferViaCardlessOperation()
	{
		clsTransferMoneyViaCardlessOperationScreen::ShowCardlessDepositScreen();
	}

	static void _Logout()
	{
		CurrentClient = clsBankClient::Find("");
	}

	static void _PerformMainMenuOptions(enMainMenuOptions Option)
	{
		switch (Option)
		{
		case enMainMenuOptions::eQuickWithdraw:
			system("cls");
			_QuickWithdrawScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eNormalWithdraw:
			system("cls");
			_NormalWithdrawScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eDeposit:
			system("cls");
			_DepositScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eCheckBalance:
			system("cls");
			_CheckBalanceScreen();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eDepositCardless:
			system("cls");
			_TransferViaCardlessOperation();
			_GoBackToMainMenu();
			break;

		case enMainMenuOptions::eLogout:
			system("cls");
			_Logout();
		}
	}
	

public:

	static void ShowMainMenuScreen()
	{
		system("cls");
		_DrawScreenHeader("ATM Main Screen");
		
		std::string MainMenu[6] = { "Quick Withdraw", "Normal Withdraw", "Deposit", "Check Balance", "Send Money Via Cardless Operation", "Logout" };
		_PrintMenu("Main Menu", MainMenu, 6, 30);
		_PerformMainMenuOptions((enMainMenuOptions)_ReadMainMenuOption());
	}
};

