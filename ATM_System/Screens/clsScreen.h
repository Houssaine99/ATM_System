#pragma once

#include <iostream>
#include <string>
#include <iomanip>

#include "../Lib/clsUtil.h"
#include "../Global.h"



class clsScreen
{

protected:

	static void _DrawScreenHeader(std::string Title, std::string SubTitle = "")
	{
		clsUtil::DrawLine();
		clsUtil::PrintTitle(Title);

		if (SubTitle != "")
			clsUtil::PrintTitle(SubTitle);

		clsUtil::DrawLine();

		std::cout << "\n" << "\t-> " << clsUtil::ColorTextBackGround(clsUtil::BLUE, "User:") << clsUtil::ColorText(clsUtil::LIGHTGREEN, " >>");

		if (CurrentClient.IsEmpty())
			std::cout << clsUtil::ColorTextBackGround(clsUtil::RED, "No client loged in") << clsUtil::ColorText(clsUtil::LIGHTGREEN, "<<") << std::endl;
		else
			std::cout << clsUtil::ColorTextBackGround(clsUtil::BLUE, CurrentClient.FullName()) << clsUtil::ColorText(clsUtil::LIGHTGREEN, "<<") << std::endl;

		std::cout << "\t-> " << clsUtil::ColorTextBackGround(clsUtil::BLUE, "Date:") << clsUtil::ColorText(clsUtil::LIGHTGREEN, " >>") << clsDate::GetSystemDateString() << clsUtil::ColorText(clsUtil::LIGHTGREEN, "<<") << std::endl;
		std::cout << "\t-> " << clsUtil::ColorTextBackGround(clsUtil::BLUE, "ATM Balance:") << clsUtil::ColorText(clsUtil::LIGHTGREEN, " >>") << clsUtil::ColorText(clsUtil::BLUE, std::to_string(ATMBalance) + " $") << clsUtil::ColorText(clsUtil::LIGHTGREEN, "<<") << "\n\n";


	}

	static void _DrawSubHeader(std::string Title, std::string SubTitle = "")
	{
		clsUtil::DrawLine('=', 58, 30);
		clsUtil::PrintTitle(Title, 60, 30);

		if (SubTitle != "")
			clsUtil::PrintTitle(SubTitle, 60, 30);

		clsUtil::DrawLine('=', 58, 30);

	}

	static void _PrintMenu(std::string MenuTitle, std::string MenuOptions[], int Size, short LeadingSpaces)
	{
		_DrawSubHeader(MenuTitle);
		std::cout << "\n";
		for (int i = 0; i < Size; i++)
		{
			std::cout << std::left << std::setw(LeadingSpaces) << "" << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[");
			std::cout << clsUtil::ColorTextBackGround(clsUtil::BLUE, std::to_string(i + 1));
			std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "] " + MenuOptions[i] + ".\n");
		}

		std::cout << "\n";
		clsUtil::DrawLine('=', 58, 30);
	}

	static bool _ConfirmationMessage()
	{
		char Answer = 'n';

		std::cout << "\n" << std::left << std::setw(30) << "" << "Are you sure you want to perform this operation " << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[Y/N]") << "? _";
		std::cin >> Answer;

		if (toupper(Answer) == 'Y')
			return true;
		else
			return false;
	}

	static char _PerformAnotherOperation()
	{
		char Answer = 0;

		std::cout << "\n";
		clsUtil::LeadingSpaces(30);
		std::cout << "Do you want to perfrom another withdraw operation " << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[Y/N]") << "? _";
		std::cin >> Answer;

		return Answer;
	}

};

