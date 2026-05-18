#pragma once

#include "Core/clsBankClient.h";
#include "Core/clsReceipt.h"
#include <iostream>

clsBankClient CurrentClient = clsBankClient::Find("");
std::string clsBankClient::FilePath = "../../Bank_System(Fully By Me)/Bank_System(Fully By Me)/Data/Clients.txt";
std::string clsReceipt::ReceiptFilePath = "../../Bank_System(Fully By Me)/Bank_System(Fully By Me)/Data/ReceiptHistory.txt";
long int ATMBalance = clsUtil::RandomNumber(100, 1000000);
bool IsFirstRun = true;

