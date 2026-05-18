#pragma once

#include "clsScreen.h"
#include "../Lib/clsInputValidate.h"

class clsTransferMoneyViaCardlessOperationScreen : protected clsScreen
{
private:

	static std::string _ReadRecipientName()
	{
		std::string Recipient;
		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Please Enter Recipient Name: _";
		Recipient = clsInputValidate::ReadString();

		return Recipient;
	}

	static int _ReadAmount()
	{
		int Amount = 0;

		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Enter amount to transfer between " << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[100$ / 100000$]") << ": _";
		Amount = clsInputValidate::ReadPositiveIntNumber();

		return Amount;
	}

	static void _PerformTransferOperation(float Amount, clsReceipt::enStatus& Status, std::string RecipientName, std::string& TransferCode)
	{
		if (_ConfirmationMessage())
		{
			if (Amount <= 100 || Amount > 100000)
			{
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorText(clsUtil::RED, "Amount Exeeds Limits! Please Enter Amount between 100$ and 100000$\n\n");
				Status = clsReceipt::enStatus::eFailed;
				return;
			}
			
			
			clsUtil::LeadingSpaces(30);
			if (CurrentClient.Withdraw(Amount))
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, "Operation Done Successfully.")) << std::endl;
				Status = clsReceipt::enStatus::eSucceed;
				clsBankClient::SaveCardlessTransferInfo(Amount, RecipientName, TransferCode);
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

	static void _PrintCardlessTransferCard(std::string RecipientName, std::string TransferCode, float Amount)
	{
		std::cout << "\n";

		clsUtil::DrawLine('.', 58, 30);

		clsUtil::LeadingSpaces(30);
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "-> Transfer Code        :       ")
			<< clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, TransferCode)) << std::endl;

		clsUtil::LeadingSpaces(30);
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "-> Recipient Name       :       ")
			<< clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, RecipientName)) << std::endl;

		clsUtil::LeadingSpaces(30);
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "-> Amount($)            :       ")
			<< clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, std::to_string(Amount) + "$")) << std::endl;

		clsUtil::DrawLine('.', 58, 30);
	}

public:

	static void ShowCardlessDepositScreen()
	{
		_DrawScreenHeader("Cardless Transfer Screen");
		clsUtil::DrawLine('=', 58, 30);

		float BalanceBeforeWithdraw = CurrentClient.AccountBalance;
		std::string TransferCode;
		clsReceipt::enStatus Status;
		std::string RecipientName = _ReadRecipientName();
		float Amount = static_cast<float>(_ReadAmount());

		_PerformTransferOperation(Amount, Status, RecipientName, TransferCode);
		
		if(Status == clsReceipt::enStatus::eSucceed)
			_PrintCardlessTransferCard(RecipientName, TransferCode, Amount);

		clsReceipt Receipt(clsReceipt::enOperationType::eCardlessTransfer, Status);
		Receipt.GenerateReceipt(CurrentClient, Amount, BalanceBeforeWithdraw);
	}
};

