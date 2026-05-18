#pragma once

#include "clsScreen.h"
#include "../Core/clsReceipt.h"

class clsQuickWithdrawScreen : protected clsScreen
{
private:
	enum enQuickWithdrawMenuOptions {eOption_1 = 1, eOption_2 = 2, eOption_3 = 3, eOption_4 = 4, eOption_5 = 5, eOption_6 = 6, eOption_7 = 7, eOption_8 = 8, eExit = 9};

	static short _ReadQuickWithdrawMenuOption()
	{

		short Answer = 0;
		std::cout << std::left << std::setw(30) << "" << "Choose withdrawal amount  or exit ";
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[1 to 9]") << "? _";
		Answer = clsInputValidate::ReadIntNumberBetween(1, 9, clsUtil::ColorText(clsUtil::RED, "Invalid Choice! Enter number between [1 and 9] _"));

		return Answer;
	}

	static float _GetQuickWithdrawAmount(enQuickWithdrawMenuOptions Option)
	{
		switch (Option)
		{
		case enQuickWithdrawMenuOptions::eOption_1:
			return 20;

		case enQuickWithdrawMenuOptions::eOption_2:
			return 50;

		case enQuickWithdrawMenuOptions::eOption_3:
			return 100;

		case enQuickWithdrawMenuOptions::eOption_4:
			return 200;

		case enQuickWithdrawMenuOptions::eOption_5:
			return 400;

		case enQuickWithdrawMenuOptions::eOption_6:
			return 600;

		case enQuickWithdrawMenuOptions::eOption_7:
			return 800;

		case enQuickWithdrawMenuOptions::eOption_8:
			return 1000;

		case enQuickWithdrawMenuOptions::eExit:
			return 0;
		}
	}

	static void _PerformWithdrawOperation(float Amount, clsReceipt::enStatus &Status)
	{

		if (_ConfirmationMessage())
		{
			if (ATMBalance < Amount) {
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorText(clsUtil::RED, "Insuffisant ATM cash! Try another amount.\n");
				Status = clsReceipt::enStatus::eFailed;
				return;
			}
			


			clsUtil::LeadingSpaces(30);
			if (CurrentClient.Withdraw(Amount))
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, "Operation Done Successfully.")) << std::endl;
				ATMBalance -= Amount;
				Status = clsReceipt::enStatus::eSucceed;
			}
			else
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::RED, clsUtil::ColorText(clsUtil::BLACK, "Operation Faild! Insuffisant Balance.")) << std::endl;
				Status = clsReceipt::enStatus::eFailed;
			}
		}
		else
			Status = clsReceipt::enStatus::eCancelled;
	}

protected:

	static void _PrintMenu(std::string MenuTitle, std::string MenuOptions[], int Size, short LeadingSpaces)
	{
		_DrawSubHeader(MenuTitle);
		std::cout << "\n";
		for (int i = 0; i < Size; i++)
		{
			std::cout << std::left << std::setw(LeadingSpaces) << "" << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[");
			std::cout << clsUtil::ColorTextBackGround(clsUtil::BLUE, std::to_string(i + 1));
			std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "] " + MenuOptions[i] + "\t");

			if (((i + 1) % 2) == 0)
			{
				std::cout << std::endl;
				if ((i + 1) == (Size - 1))
					std::cout << "\t\t   ";
			}
		}

		std::cout << "\n";
		clsUtil::DrawLine('=', 58, 30);

	}


public:

	static void ShowQuickWithdrawScreen()
	{
		char Answer = 'Y';
		float Amount = 0;
		float BalanceBeforeWithdraw = 0;
		clsReceipt::enStatus Status;

		do
		{
			system("cls");
			_DrawScreenHeader("Quick Withdraw Screen");
			std::string Menu[9] = { "20", "50", "100", "200", "400", "600", "800", "1000", "Exit" };
			_PrintMenu("Quick Withdraw Menu", Menu, 9, 30);

			BalanceBeforeWithdraw = CurrentClient.AccountBalance;

			std::cout << "\n";
			clsUtil::LeadingSpaces(30);
			std::cout << "[Your Balance is: " << clsUtil::ColorText(clsUtil::LIGHTGREEN, std::to_string(BalanceBeforeWithdraw) + " $") << "]\n";

			Amount = _GetQuickWithdrawAmount((enQuickWithdrawMenuOptions)_ReadQuickWithdrawMenuOption());
			

			if (Amount == 0)
				return;

			_PerformWithdrawOperation(Amount, Status);
			
			clsReceipt Receipt(clsReceipt::enOperationType::eQuickWithdraw, Status);
			Receipt.GenerateReceipt(CurrentClient, Amount, BalanceBeforeWithdraw);

			
		} while (std::toupper(_PerformAnotherOperation()) == 'Y');


	}
};

