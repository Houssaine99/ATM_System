#pragma once

#include "clsScreen.h"

class clsDepositScreen : protected clsScreen
{
private:

	static int _ReadAmount()
	{
		int Amount = 0;

		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Insert deposit banknote greater or equal 50$ : _";
		Amount = clsInputValidate::ReadPositiveIntNumber();

		return Amount;
	}

	static void _PerformDepsitOperation(float Amount, clsReceipt::enStatus& Status)
	{
		if (_ConfirmationMessage())
		{
			clsUtil::LeadingSpaces(30);
			if (Amount > 50)
			{
				CurrentClient.Deposit(Amount);
				ATMBalance += Amount;
				std::cout << clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, "Operation Done Successfully.")) << std::endl;
				Status = clsReceipt::enStatus::eSucceed;
			}
			else
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::RED, clsUtil::ColorText(clsUtil::BLACK, "Operation Faild! This banknote cannot be processed by the ATM.")) << std::endl;
				Status = clsReceipt::enStatus::eFailed;
			}
		}
		else
			Status = clsReceipt::enStatus::eCancelled;
	}

public:

	static void ShowDepositScreen()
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
			_PerformDepsitOperation(Amount, Status);

			clsReceipt Receipt(clsReceipt::enOperationType::eDeposit, Status);
			Receipt.GenerateReceipt(CurrentClient, Amount, BalanceBeforeWithdraw);


		} while (toupper(_PerformAnotherOperation()) == 'Y');
	}
};

