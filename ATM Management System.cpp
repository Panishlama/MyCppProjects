#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <cctype>
#include <limits>
#include <functional>
#include <conio.h>

using namespace std;

// Class to hold account information
class Account {
public:
    string name;
    string accNo;
    size_t pinHash; // Hashed PIN
    double balance;

    // Constructor to initialize account details
    Account(string name, string accNo, size_t pinHash, double balance)
        : name(name), accNo(accNo), pinHash(pinHash), balance(balance) {}

    // Default constructor
    Account() : name(""), accNo(""), pinHash(0), balance(0.0) {}
};

unordered_map<string, Account> accounts;
const string FILE_NAME = "accounts.txt";

// Function to hash PIN using a simple hash function
size_t hashPin(const string& pin) {
    size_t hash = 0;
    for (char ch : pin) {
        hash = hash * 31 + ch; // Simple hashing algorithm
    }
    return hash;
}

// Function to validate name (only alphabets allowed)
bool isValidName(const string& name) {
    for (char ch : name) {
        if (!isalpha(ch) && ch != ' ') return false;
    }
    return true;
}

// Function to take PIN input securely and hash it
size_t getHashedPin() {
    string pin;
    char ch;
    cout << "Enter 4-digit PIN: ";
    while (pin.length() < 4) {
        ch = _getch();
        if (isdigit(ch)) {
            pin += ch;
            cout << '*';
        }
    }
    cout << endl;
    return hashPin(pin);
}

// Function to load accounts from file
void loadAccounts() {
    ifstream file(FILE_NAME);
    if (file.is_open()) {
        Account acc;
        while (file >> ws && getline(file, acc.name) && file >> acc.accNo >> acc.pinHash >> acc.balance) {
            accounts[acc.accNo] = acc;
        }
        file.close();
    }
}

// Function to save accounts to file
void saveAccounts() {
    ofstream file(FILE_NAME);
    if (file.is_open()) {
        for (const auto &pair : accounts) {
            file << pair.second.name << "\n" << pair.second.accNo << " " << pair.second.pinHash << " " << pair.second.balance << "\n";
        }
        file.close();
    }
}

// Function to create a new account
void createAccount() {
    Account newAccount;
    cout << "Enter Account Holder Name: ";
    cin.ignore();
    getline(cin, newAccount.name);
    
    while (!isValidName(newAccount.name)) {
        cout << "Invalid name! Use only alphabets. Enter again: ";
        getline(cin, newAccount.name);
    }
    
    cout << "Enter Account Number: ";
    cin >> newAccount.accNo;
    cin.ignore(); // Fix: Prevent buffer issues
    newAccount.pinHash = getHashedPin();
    cout << "Enter Initial Balance: ";
    cin >> newAccount.balance;

    accounts[newAccount.accNo] = newAccount;
    saveAccounts();
    cout << "Account created successfully!\n";
}

// Function for deposit
void deposit() {
    string accNo;
    size_t pinHash;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(); // Fix: Prevent buffer issues
    pinHash = getHashedPin();

    if (accounts.find(accNo) != accounts.end() && accounts[accNo].pinHash == pinHash) {
        cout << "Enter Amount to Deposit: ";
        cin >> amount;
        accounts[accNo].balance += amount;
        saveAccounts();
        cout << "Deposit successful! New Balance: " << accounts[accNo].balance << "\n";
    } else {
        cout << "Invalid Account Number or PIN!\n";
    }
}

// Function for withdrawal
void withdraw() {
    string accNo;
    size_t pinHash;
    double amount;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(); // Fix: Prevent buffer issues
    pinHash = getHashedPin();

    if (accounts.find(accNo) != accounts.end() && accounts[accNo].pinHash == pinHash) {
        cout << "Enter Amount to Withdraw: ";
        cin >> amount;
        if (amount <= accounts[accNo].balance) {
            accounts[accNo].balance -= amount;
            saveAccounts();
            cout << "Withdrawal successful! New Balance: " << accounts[accNo].balance << "\n";
        } else {
            cout << "Insufficient funds!\n";
        }
    } else {
        cout << "Invalid Account Number or PIN!\n";
    }
}

// Function to show balance
void showBalance() {
    string accNo;
    size_t pinHash;
    cout << "Enter Account Number: ";
    cin >> accNo;
    cin.ignore(); // Fix: Prevent buffer issues
    pinHash = getHashedPin();

    if (accounts.find(accNo) != accounts.end() && accounts[accNo].pinHash == pinHash) {
        cout << "Account Holder Name: " << accounts[accNo].name << "\n";
        cout << "Current Balance: " << accounts[accNo].balance << "\n";
    } else {
        cout << "Invalid Account Number or PIN!\n";
    }
}

int main() {
    loadAccounts(); // Load accounts at the start
    int choice;

    while (true) {
        cout << "\nATM Management System\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Show Balance\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                showBalance();
                break;
            case 5:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
