# 🏧 ATM System

A console-based ATM simulation built in **C++**, fully integrated with the [Bank System](https://github.com/Houssaine99/Bank_System-Full-.git) project. The ATM reads client data directly from the Bank System's data files, allowing real-time interaction with actual bank accounts — making both systems work as a unified banking ecosystem.

---

## 📌 Overview

The ATM System is a standalone C++ console application that simulates a real Automated Teller Machine. It connects to the Bank System's client database and receipt history, meaning every transaction performed at the ATM is reflected in the bank's records and vice versa.

The system supports both card-based login and a **cardless withdrawal** feature — a modern banking concept where users can withdraw cash using only a transfer code and their name, without needing a physical card.

---

## 🔗 Integration with Bank System

The ATM System is not a standalone database — it **shares data files** with the Bank System project:

| Data File | Source |
|---|---|
| `Clients.txt` | Bank System — client accounts & balances |
| `ReceiptHistory.txt` | Bank System — shared transaction receipts |
| `TransferLog.txt` | Bank System — shared transfer log |
| `CardlessData.txt` | ATM System — cardless transfer records |
| `TransferCode.txt` | ATM System — unique transfer code registry |
| `ReciptIDs.txt` | ATM System — unique transaction ID registry |

> ⚠️ Both projects must reside in sibling directories with the original folder names for the file paths to resolve correctly.

---

## ✨ Features

### 🔐 Authentication
- Card-based login using **Account Number** and **PIN Code**
- PIN codes are **encrypted** in storage for security
- Login lockout after **3 failed attempts**
- Animated ATM splash screen on first launch

### 💸 Quick Withdraw
- Preset withdrawal amounts: **$20, $50, $100, $200, $400, $600, $800, $1000**
- Real-time ATM cash balance check before dispensing
- Insufficient balance and insufficient ATM cash are both handled gracefully

### 💵 Normal Withdraw
- Enter any custom amount — must be a **multiple of 5**
- Validates against both the client's account balance and the ATM's available cash

### 🏦 Deposit
- Insert banknotes of **$50 or more**
- Banknotes below $50 are rejected (ATM policy)
- Deposited amount is added to both the client balance and the ATM cash reserve

### 📊 Check Balance
- Instantly displays the current account balance in a formatted card

### 📤 Send Money via Cardless Operation (Logged-in)
- Transfer an amount between **$100 and $100,000** to a recipient by name
- Generates a unique encrypted **Transfer Code** (format: `TC########`)
- The recipient can collect the cash at any ATM without a card

### 📥 Cardless Withdraw (No Card Needed)
- Available from the **main screen** without login
- Recipient enters their name and the Transfer Code
- System validates and dispenses cash, then removes the one-time code

### 🧾 Receipt System
- Every transaction (withdraw, deposit, cardless) generates a detailed **receipt**
- Receipts include: Account Number, Client Name, Date/Time, Amount, Balance Before & After, Operation Type, Status, and a unique **Transaction ID**
- Receipt history is saved to a shared file accessible by the Bank System
- Status is color-coded: ✅ Succeed (green), ❌ Failed (red), 🔵 Cancelled (cyan)

---

## 🏗️ Project Structure

```
ATM_System/
├── ATM_System.cpp          # Entry point
├── Global.h                # Global state (CurrentClient, ATMBalance, file paths)
├── Core/
│   ├── clsPerson.h         # Base person class (FirstName, LastName, Email, Phone)
│   ├── clsBankClient.h     # Full client model + all transaction logic
│   └── clsReceipt.h        # Receipt generation and history management
├── Screens/
│   ├── clsScreen.h                                  # Base screen class
│   ├── clsMainScreen.h                              # ATM splash screen & main menu
│   ├── clsLoginScreen.h                             # Card login with lockout
│   ├── clsMainMenuScreen.h                          # Post-login ATM menu
│   ├── clsQuickWithdrawScreen.h                     # Quick withdraw with preset amounts
│   ├── clsNormalWithdrawScreen.h                    # Custom amount withdraw
│   ├── clsDepositScreen.h                           # Cash deposit
│   ├── clsCheckBalanceScreen.h                      # Balance display
│   ├── clsCardLessWithdrawScreen.h                  # Cardless withdrawal (no login)
│   └── clsTransferMoneyViaCardlessOperationScreen.h # Send money via cardless code
├── Lib/
│   ├── clsUtil.h           # Console utilities (colors, drawing, encryption, random)
│   ├── clsString.h         # String manipulation helpers
│   ├── clsInputValidate.h  # Input validation (int ranges, strings)
│   └── clsDate.h           # Date & time utilities
└── Data/
    ├── CardlessData.txt     # Pending cardless transfers
    ├── TransferCode.txt     # Registry of generated transfer codes
    └── ReciptIDs.txt        # Registry of generated transaction IDs
```

---

## 🧠 Key Design Decisions

- **OOP with header-only classes** — Each screen and core class lives in its own `.h` file, keeping concerns cleanly separated.
- **Static screen methods** — All screens use static methods, so they can be called directly without instantiation, mirroring a stateless screen-routing pattern.
- **Shared file database** — Rather than duplicating data, the ATM reads and writes directly to the Bank System's flat-file database, ensuring consistency across both applications.
- **Encrypted PIN & Transfer Codes** — Client PINs and cardless transfer codes are encrypted before being written to disk using the `clsUtil::EncryptText()` / `DecryptText()` functions.
- **ATM Cash Reserve** — Each session initializes a random ATM cash balance (`$100 – $1,000,000`), simulating real ATM cash availability limits independently of client balances.
- **One-time Transfer Codes** — Cardless codes are single-use; once redeemed, the record is deleted from `CardlessData.txt` to prevent reuse.

---

## 🚀 Getting Started

### Prerequisites
- Windows OS (uses `system("cls")` and `__declspec(property)`)
- Visual Studio 2019 or later (solution files included)

### Setup
1. Clone or download both **Bank_System** and **ATM_System** into sibling directories:
   ```
   Projects/
   ├── Bank_System(Fully By Me)/
   └── ATM_System/
   ```
2. Open `ATM_System.sln` in Visual Studio.
3. Build in **Debug x64** mode.
4. Run the executable from within the `ATM_System/` directory so relative data file paths resolve correctly.

> The `Global.h` file contains hardcoded relative paths to the Bank System's data files. Ensure the folder names match exactly.

---

## 📋 ATM Menu Flow

```
[ATM Main Screen]
├── [1] Login
│   ├── Enter Account Number + PIN
│   ├── (3 failed attempts → locked)
│   └── [ATM Main Menu]
│       ├── [1] Quick Withdraw
│       ├── [2] Normal Withdraw
│       ├── [3] Deposit
│       ├── [4] Check Balance
│       ├── [5] Send Money Via Cardless Operation
│       └── [6] Logout
├── [2] Cardless Withdraw (no login needed)
│   └── Enter Name + Transfer Code → Dispense Cash
└── [3] Exit
```

---

## 🛠️ Built With

- **C++17**
- **Visual Studio** (MSVC toolchain)
- **File-based storage** (flat `.txt` files with `#//# ` delimiter)

---

## 🙏 Special Thanks

A heartfelt thank you to **Mohamed Abu-Hadhoud** from [ProgrammingAdvices.com](https://www.programmingadvices.com) for his outstanding teaching, mentorship, and dedication to making programming concepts clear, practical, and accessible. This project — and the Bank System it integrates with — would not have been possible without the solid C++ foundation and real-world software design principles learned through his courses.

---

## 📄 License

This project is built for educational purposes as part of a C++ learning journey.
