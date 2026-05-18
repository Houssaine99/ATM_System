#pragma once

#include "clsScreen.h"

class clsCardLessWithdrawScreen : protected clsScreen
{
private:

	static std::string _ReadRecipientName()
	{
		std::string Recipient;
		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Please Enter Your Name: _";
		Recipient = clsInputValidate::ReadString();

		return Recipient;
	}

	static std::string _ReadTransferCode()
	{
		std::string TransferCode;
		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Please Enter Transfer Code: _";
		TransferCode = clsInputValidate::ReadString();

		return TransferCode;
	}

	static void _Receipt(clsBankClient::stCardlessTransferRecord Record)
	{
		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "-> Recipient Name    : " << Record.RecipientName << std::endl;
		clsUtil::LeadingSpaces(30);
		std::cout << "-> Withdraw Amount   : " << Record.Amount << "$" << std::endl;
		clsUtil::LeadingSpaces(30);
		std::cout << "-> Transfer Code     : " << Record.TransferCode << std::endl;
	}

	static bool _PerformCardlessWithdrawOperation(std::string RecipientName, std::string TransferCode, clsBankClient::stCardlessTransferRecord& Record)
	{
		Record = clsBankClient::FindCardlessTransferByTrasferCodeAndRecipientName(RecipientName, TransferCode);

		if (_ConfirmationMessage())
		{
			
			if (Record.Amount > ATMBalance)
			{
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorText(clsUtil::RED, "Insuffisant ATM cash!\n");
				return false;
			}

			clsUtil::LeadingSpaces(30);
			if (clsBankClient::IsCardlessTransferExist(RecipientName, TransferCode, Record))
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::LIGHTGREEN, clsUtil::ColorText(clsUtil::BLACK, "Operation Done Successfully.")) << std::endl;
				ATMBalance -= Record.Amount;
				return true;
			}
			else
			{
				std::cout << clsUtil::ColorTextBackGround(clsUtil::RED, clsUtil::ColorText(clsUtil::BLACK, "Operation Faild! Transfer Not Found!")) << std::endl;
				return false;
			}
		}

		return false;
	}

public:

	static void ShowCardlessWithdrawScreen()
	{
		std::string RecipientName, TransferCode;
		clsBankClient::stCardlessTransferRecord Record;
		char PerformAnotherOperation = 'Y';

		do
		{
			system("cls");
			_DrawScreenHeader("Cardless Withdraw Screen");
			clsUtil::DrawLine('=', 58, 30);

			std::cout << "\n";

			
			RecipientName = _ReadRecipientName();
			TransferCode = _ReadTransferCode();

			if (_PerformCardlessWithdrawOperation(RecipientName, TransferCode, Record))
			{
				_Receipt(Record);
				system("pause>0");
				PerformAnotherOperation = 'n';
			}
			else
			{
				PerformAnotherOperation = _PerformAnotherOperation();
			}

		} while (toupper(PerformAnotherOperation) == 'Y');
	}
};

