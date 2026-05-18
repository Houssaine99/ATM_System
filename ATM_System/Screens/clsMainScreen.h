#pragma once

#include "clsScreen.h"
#include "../Lib/clsUtil.h"
#include "../Lib/clsInputValidate.h"
#include "clsLoginScreen.h"
#include "clsCardLessWithdrawScreen.h"

class clsMainScreen : protected clsScreen
{
private:
	
	enum enMainScreenOptions { eLogin = 1, eCardLessWithdraw = 2, eExit = 3 };

	static void _DrawSystemTitle()
	{
		short DrawingSpeed = 1;
		short LastPhraseDrawingSpeed = 50;

		if (!IsFirstRun)
		{
			DrawingSpeed = 0;
			LastPhraseDrawingSpeed = 0;
		}

		std::cout << "\n\n";
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::LIGHTGREEN, std::string(27, ' ') + "___" + std::string(12, ' ') + "___" + std::string(12, ' ') + "___\n"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::LIGHTGREEN, std::string(26, ' ') + "/\\  \\" + std::string(10, ' ') + "/\\  \\" + std::string(10, ' ') + "/\\__\\\n"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::GREEN, std::string(25, ' ') + "/::\\  \\" + std::string(9, ' ') + "\\:\\  \\" + std::string(8, ' ') + "/::|  |\n"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(std::string(24, ' ') + "/:/\\:\\  \\" + std::string(9, ' ') + "\\:\\  \\" + std::string(6, ' ') + "/:|:|  |\n", DrawingSpeed);
		clsUtil::PrintLetterByLetter(std::string(23, ' ') + "/::\\~\\:\\  \\" + std::string(8, ' ') + "/::\\  \\" + std::string(4, ' ') + "/:/|:|__|__\n", DrawingSpeed);
		clsUtil::PrintLetterByLetter(std::string(22, ' ') + "/:/\\:\\ \\:\\__\\" + std::string(6, ' ') + "/:/\\:\\__\\" + std::string(2, ' ') + "/:/ |::::\\__\\\n", DrawingSpeed);
		clsUtil::PrintLetterByLetter(std::string(22, ' ') + "\\/__\\:\\/:/  /" + std::string(5, ' ') + "/:/  \\/__/" + std::string(2, ' ') + "\\/__/~~/:/  /\n", DrawingSpeed);
		clsUtil::PrintLetterByLetter(std::string(27, ' ') + "\\::/  /" + std::string(5, ' ') + "/:/  /" + std::string(13, ' ') + "/:/  /\n", DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::GREEN, std::string(27, ' ') + "/:/  /" + std::string(6, ' ') + "\\/__/" + std::string(13, ' ') + "/:/  /\n"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::LIGHTGREEN, std::string(26, ' ') + "/:/  /" + std::string(24, ' ') + "/:/  /\n"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::LIGHTGREEN, std::string(26, ' ') + "\\/__/" + std::string(25, ' ') + "\\/__/"), DrawingSpeed);
		clsUtil::PrintLetterByLetter(clsUtil::ColorText(clsUtil::LIGHTGREEN, "____________> Secure, Fast, Close to you.\n"), LastPhraseDrawingSpeed);
	}

	static short _ReadClientOption()
	{
		short Answer = 0;
		std::cout << std::left << std::setw(30) << "" << "Choose what do you want to do ";
		std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "[1 to 3]") << "? _";
		Answer = clsInputValidate::ReadIntNumberBetween(1, 3, clsUtil::ColorText(clsUtil::RED, "Invalid Choice! Enter number between [1 and 3] _"));

		return Answer;
	}

	static void _LoginScreen()
	{
		while (true)
		{
			if (!clsLoginScreen::ShowLoginScreen())
			{
				ShowMainScreen();
				break;
			}

			ShowMainScreen();
		}
	}

	static void _CardlessWithdrawScreen()
	{
		clsCardLessWithdrawScreen::ShowCardlessWithdrawScreen();
	}

	static void _PerformMainScreenOptions(enMainScreenOptions Option)
	{
		switch (Option)
		{
		case enMainScreenOptions::eLogin:
			system("cls");
			_LoginScreen();
			break;

		case enMainScreenOptions::eCardLessWithdraw:
			system("cls");
			_CardlessWithdrawScreen();
			ShowMainScreen();
			break;

		default:
			std::cout << clsUtil::ColorText(clsUtil::LIGHTGREEN, "\n\nPress Any Key To Exit System ...");
			system("pause>0");
		}
	}

public:

	static void ShowMainScreen()
	{
		system("cls");
		_DrawSystemTitle();
		IsFirstRun = false;

		std::cout << "\n";
		std::string MenuOptions[3] = { "Login", "Cardless Withdraw", "Exit"};
		_PrintMenu("Welcome", MenuOptions, 3, 30);
		_PerformMainScreenOptions((enMainScreenOptions)_ReadClientOption());
	}
};

