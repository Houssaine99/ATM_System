#pragma once

#include "clsScreen.h"

class clsNormalWithdrawScreen : protected clsScreen
{
private:

	static int _ReadAmount()
	{
		int Amount = 0;

		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Enter an amount multiple of 5's : _";
		Amount = clsInputValidate::ReadPositiveIntNumber();

		while ((Amount % 5) != 0)
		{
			clsUtil::LeadingSpaces(30);
			std::cout << clsUtil::ColorText(clsUtil::RED, "Amount must be multiple of 5: _");
			Amount = clsInputValidate::ReadPositiveIntNumber();
		}

		return Amount;
	}

	static void _PerformWithdrawOperation(float Amount, clsReceipt::enStatus& Status)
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

public:

	static void ShowNormalWithdrawScreen()
	{
		float Amount = 0;
		float BalanceBeforeWithdraw = 0;
		clsReceipt::enStatus Status;
		
		do
		{
		
			system("cls");
			_DrawScreenHeader("Normal Withdraw Screen");
			clsUtil::DrawLine('=', 58, 30);

			BalanceBeforeWithdraw = CurrentClient.AccountBalance;

			std::cout << "\n";
			clsUtil::LeadingSpaces(30);
			std::cout << "[Your Balance is: " << clsUtil::ColorText(clsUtil::LIGHTGREEN, std::to_string(BalanceBeforeWithdraw) + " $") << "]\n";

			Amount = _ReadAmount();

			_PerformWithdrawOperation(Amount, Status);

			clsReceipt Receipt(clsReceipt::enOperationType::eNormalWithdraw, Status);
			Receipt.GenerateReceipt(CurrentClient, Amount, BalanceBeforeWithdraw);
			
			

		} while (toupper(_PerformAnotherOperation()) == 'Y');
	}
};

