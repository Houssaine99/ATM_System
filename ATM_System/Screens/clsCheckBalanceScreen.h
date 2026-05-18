#pragma once

#include "clsScreen.h"

class clsCheckBalanceScreen : protected clsScreen
{
private:

	static void ShowBalance()
	{	
		std::string Line = clsUtil::ColorText(clsUtil::LIGHTGREEN, std::to_string(CurrentClient.AccountBalance) + "$");

		std::cout << "\n";
		clsUtil::DrawLine('-', 44, 37);
		clsUtil::LeadingSpaces(37);
		clsUtil::PrintTableBoxTitle("Your Balance", 14, false);
		clsUtil::PrintTableBoxContent(Line, 36, true);
		clsUtil::DrawLine('-', 44, 37);
		std::cout << "\n";
		
	}

public:

	static void ShowCheckBalanceScreen()
	{
		_DrawScreenHeader("Show Balance Screen");
		clsUtil::DrawLine('=', 58, 30);

		ShowBalance();
	}
};

