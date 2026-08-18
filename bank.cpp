#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// Class representing an individual Bank Account
class Account {
private:
    int accountNumber;
    string pin;
    string name;
    double balance;

public:
    Account() : accountNumber(0), pin(""), name(""), balance(0.0) {}
    Account(int accNum, string p, string n, double bal) 
        : accountNumber(accNum), pin(p), name(n), balance(bal) {}

    // Getters
    int getAccountNumber() const { return accountNumber; }
    string getPin() const { return pin; }
    string getName() const { return name; }
    double getBalance() const { return balance; }

    // Financial Operations
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }

    // Convert account data to CSV string for persistence
    string toCSV() const {
        stringstream ss;
        ss << fixed << setprecision(2) << balance;
        return to_string(accountNumber) + "," + pin + "," + name + "," + ss.str();
    }

    // Factory method to parse CSV line into Account object
    static Account fromCSV(const string& line) {
        stringstream ss(line);
        string item;
        vector<string> tokens;

        while (getline(ss, item, ',')) {
            tokens.push_back(item);
        }

        if (tokens.size() == 4) {
            return Account(stoi(tokens[0]), tokens[1], tokens[2], stod(tokens[3]));
        }
        return Account();
    }

    void displayDetails() const {
        cout << left << setw(18) << "Account Number:" << accountNumber << "\n"
             << setw(18) << "Account Holder:" << name << "\n"
             << setw(18) << "Current Balance:" << "$" << fixed << setprecision(2) << balance << "\n";
    }
};

// Manager Class for System Logic and File IO
class BankManager {
private:
    const string fileName = "bank_accounts.txt";

    // Helper: Check if account exists
    bool accountExists(int accNum) {
        ifstream file(fileName);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                Account acc = Account::fromCSV(line);
                if (acc.getAccountNumber() == accNum) {
                    file.close();
                    return true;
                }
            }
        }
        file.close();
        return false;
    }

    // Helper: Find account by number
    bool getAccount(int accNum, Account& foundAcc) {
        ifstream file(fileName);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                Account acc = Account::fromCSV(line);
                if (acc.getAccountNumber() == accNum) {
                    foundAcc = acc;
                    file.close();
                    return true;
                }
            }
        }
        file.close();
        return false;
    }

    // Helper: Update record in persistent file storage
    bool updateAccountInFile(const Account& updatedAcc) {
        ifstream inFile(fileName);
        if (!inFile.is_open()) return false;

        ofstream outFile("temp.txt");
        string line;
        bool success = false;

        while (getline(inFile, line)) {
            if (!line.empty()) {
                Account acc = Account::fromCSV(line);
                if (acc.getAccountNumber() == updatedAcc.getAccountNumber()) {
                    outFile << updatedAcc.toCSV() << "\n";
                    success = true;
                } else {
                    outFile << line << "\n";
                }
            }
        }

        inFile.close();
        outFile.close();

        remove(fileName.c_str());
        rename("temp.txt", fileName.c_str());
        return success;
    }

    // Helper: Clear cin input buffer
    void clearBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    // 1. Create Account
    void createAccount() {
        int accNum;
        string pin, name;
        double initialDeposit;

        cout << "\n=========================================\n";
        cout << "           CREATE NEW ACCOUNT            \n";
        cout << "=========================================\n";

        cout << "Enter Desired Account Number: ";
        while (!(cin >> accNum) || accNum <= 0) {
            cout << "Invalid input. Enter a positive integer for Account Number: ";
            clearBuffer();
        }

        if (accountExists(accNum)) {
            cout << "\nError: Account Number " << accNum << " already exists!\n";
            return;
        }

        cout << "Set 4-Digit Security PIN: ";
        cin >> pin;

        clearBuffer();
        cout << "Enter Full Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit Amount: $";
        while (!(cin >> initialDeposit) || initialDeposit < 0) {
            cout << "Invalid amount. Enter a positive deposit value: $";
            clearBuffer();
        }

        Account newAcc(accNum, pin, name, initialDeposit);

        ofstream file(fileName, ios::app);
        if (file.is_open()) {
            file << newAcc.toCSV() << "\n";
            file.close();
            cout << "\nAccount successfully created!\n";
        } else {
            cout << "\nError opening file system for saving.\n";
        }
    }

    // 2. Deposit Money
    void depositMoney() {
        int accNum;
        string pin;
        double amount;

        cout << "\n--- Deposit Money ---\n";
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account acc;
        if (!getAccount(accNum, acc)) {
            cout << "Error: Account not found.\n";
            return;
        }

        cout << "Enter Security PIN: ";
        cin >> pin;

        if (acc.getPin() != pin) {
            cout << "Authentication failed: Incorrect PIN.\n";
            return;
        }

        cout << "Enter Deposit Amount: $";
        while (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount. Enter a positive value: $";
            clearBuffer();
        }

        acc.deposit(amount);

        if (updateAccountInFile(acc)) {
            cout << "\nDeposit Successful!\n";
            cout << "New Balance: $" << fixed << setprecision(2) << acc.getBalance() << "\n";
        } else {
            cout << "Transaction failed due to storage error.\n";
        }
    }

    // 3. Withdraw Money
    void withdrawMoney() {
        int accNum;
        string pin;
        double amount;

        cout << "\n--- Withdraw Money ---\n";
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account acc;
        if (!getAccount(accNum, acc)) {
            cout << "Error: Account not found.\n";
            return;
        }

        cout << "Enter Security PIN: ";
        cin >> pin;

        if (acc.getPin() != pin) {
            cout << "Authentication failed: Incorrect PIN.\n";
            return;
        }

        cout << "Current Balance: $" << fixed << setprecision(2) << acc.getBalance() << "\n";
        cout << "Enter Withdrawal Amount: $";
        while (!(cin >> amount) || amount <= 0) {
            cout << "Invalid amount. Enter a positive value: $";
            clearBuffer();
        }

        if (acc.withdraw(amount)) {
            if (updateAccountInFile(acc)) {
                cout << "\nWithdrawal Successful!\n";
                cout << "Remaining Balance: $" << fixed << setprecision(2) << acc.getBalance() << "\n";
            } else {
                cout << "Transaction failed due to storage error.\n";
            }
        } else {
            cout << "\nTransaction Declined: Insufficient funds.\n";
        }
    }

    // 4. Check Balance / Display Account
    void checkBalance() {
        int accNum;
        string pin;

        cout << "\n--- Account Balance Inquiry ---\n";
        cout << "Enter Account Number: ";
        cin >> accNum;

        Account acc;
        if (!getAccount(accNum, acc)) {
            cout << "Error: Account not found.\n";
            return;
        }

        cout << "Enter Security PIN: ";
        cin >> pin;

        if (acc.getPin() != pin) {
            cout << "Authentication failed: Incorrect PIN.\n";
            return;
        }

        cout << "\n-----------------------------------------\n";
        acc.displayDetails();
        cout << "-----------------------------------------\n";
    }

    // 5. Admin: Display All Accounts Summary
    void displayAllAccounts() {
        ifstream file(fileName);
        if (!file.is_open()) {
            cout << "\nNo records found (file does not exist).\n";
            return;
        }

        string line;
        bool found = false;

        cout << "\n--------------------------------------------------------------\n";
        cout << left << setw(15) << "Account No" << setw(30) << "Holder Name" << setw(15) << "Balance" << "\n";
        cout << "--------------------------------------------------------------\n";

        while (getline(file, line)) {
            if (!line.empty()) {
                Account acc = Account::fromCSV(line);
                cout << left << setw(15) << acc.getAccountNumber() 
                     << setw(30) << acc.getName() 
                     << "$" << fixed << setprecision(2) << acc.getBalance() << "\n";
                found = true;
            }
        }
        file.close();

        if (!found) {
            cout << "No bank records available.\n";
        }
        cout << "--------------------------------------------------------------\n";
    }
};

int main() {
    BankManager bank;
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "        SECURE BANK MANAGEMENT SYSTEM    \n";
        cout << "=========================================\n";
        cout << "1. Open New Account\n";
        cout << "2. Deposit Funds\n";
        cout << "3. Withdraw Funds\n";
        cout << "4. Check Balance / Account Info\n";
        cout << "5. Display All Accounts (Admin Summary)\n";
        cout << "6. Exit\n";
        cout << "=========================================\n";
        cout << "Select Option (1-6): ";

        if (!(cin >> choice)) {
            cout << "Invalid entry. Please enter a valid menu number (1-6).\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: bank.createAccount(); break;
            case 2: bank.depositMoney(); break;
            case 3: bank.withdrawMoney(); break;
            case 4: bank.checkBalance(); break;
            case 5: bank.displayAllAccounts(); break;
            case 6: cout << "\nThank you for using our banking services. Goodbye!\n"; break;
            default: cout << "\nInvalid choice. Please select from 1 to 6.\n";
        }
    } while (choice != 6);

    return 0;
}