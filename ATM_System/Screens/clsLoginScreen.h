#pragma once

#include <iostream>

#include "clsScreen.h"
#include "../Lib/clsInputValidate.h"
#include "clsMainMenuScreen.h"

class clsLoginScreen : protected clsScreen
{
private:

	static bool _Login()
	{
		bool LoginFaild = false;
		short FaildLoginCount = 0;
		std::string AccountNumber;
		std::string PINCode;

		clsUtil::DrawLine('=', 58, 30);
		do
		{
			if (LoginFaild)
			{
				FaildLoginCount++;
				std::cout << "\n";
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorText(clsUtil::RED, "Invalid Account Number/PIN Code!\n");
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorText(clsUtil::RED, "You Have " + std::to_string(3 - FaildLoginCount) + " Trial(s) To Login.\n");
			}

			if (FaildLoginCount == 3)
			{
				std::cout << "\n\n";
				clsUtil::LeadingSpaces(30);
				std::cout << clsUtil::ColorTextBackGround(clsUtil::RED, "You Are Locked After 3 Faild Trials :-(.") << "\n\n";
				return false;
			}

			std::cout << "\n";
			clsUtil::LeadingSpaces(30);
			std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "Please Enter Account Number: _");
			AccountNumber = clsInputValidate::ReadString();

			clsUtil::LeadingSpaces(30);
			std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "Please Enter PIN Code: ");
			PINCode = clsInputValidate::ReadString();

			CurrentClient = clsBankClient::Find(AccountNumber, PINCode);
			LoginFaild = CurrentClient.IsEmpty();

		} while (LoginFaild);

		clsMainMenuScreen::ShowMainMenuScreen();
		
		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("Login Screen");
		return _Login();
	}

};

