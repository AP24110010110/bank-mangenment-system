#include <iostream>
#include <string>
#include <iomanip>  // For formatting output

using namespace std;

// Account class to represent a bank account
class Account {
private:
    string name;
    long long accountNumber;  // Using long long for larger account numbers
    double balance;
    string pin;  // Added PIN for security

public:
    // Constructor
    Account(string n, long long accNum, string p, double bal = 0.0) : name(n), accountNumber(accNum), pin(p), balance(bal) {}

    // Getters
    string getName() const { return name; }
    long long getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }
    string getPin() const { return pin; }

    // Deposit money
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited $" << fixed << setprecision(2) << amount << ". New balance: $" << balance << endl;
        } else {
            cout << "Invalid deposit amount." << endl;
        }
    }

    // Withdraw money
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrew $" << fixed << setprecision(2) << amount << ". New balance: $" << balance << endl;
        } else {
            cout << "Invalid withdrawal amount or insufficient funds." << endl;
        }
    }

    // Display account details (requires PIN verification externally)
    void display() const {
        cout << "Account Holder: " << name << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: $" << fixed << setprecision(2) << balance << endl;
    }
};

// Bank class to manage multiple accounts using a fixed-size array
class Bank {
private:
    static const int MAX_ACCOUNTS = 100;  // Fixed size array
    Account* accounts[MAX_ACCOUNTS];  // Array of pointers to Account objects
    int accountCount = 0;
    long long nextAccountNumber = 1001;  // Starting account number

public:
    // Destructor to clean up dynamically allocated accounts
    ~Bank() {
        for (int i = 0; i < accountCount; ++i) {
            delete accounts[i];
        }
    }

    // Create a new account
    void createAccount(string name, string pin) {
        if (accountCount < MAX_ACCOUNTS) {
            accounts[accountCount] = new Account(name, nextAccountNumber++, pin);
            cout << "Account created successfully! Account Number: " << accounts[accountCount]->getAccountNumber() << endl;
            accountCount++;
        } else {
            cout << "Maximum accounts reached." << endl;
        }
    }

    // Find account by number
    Account* findAccount(long long accNum) {
        for (int i = 0; i < accountCount; ++i) {
            if (accounts[i]->getAccountNumber() == accNum) {
                return accounts[i];
            }
        }
        return nullptr;
    }

    // Deposit to an account with PIN verification
    void depositToAccount(long long accNum, double amount) {
        Account* acc = findAccount(accNum);
        if (acc) {
            string enteredPin;
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (enteredPin == acc->getPin()) {
                acc->deposit(amount);
            } else {
                cout << "Incorrect PIN. Access denied." << endl;
            }
        } else {
            cout << "Account not found." << endl;
        }
    }

    // Withdraw from an account with PIN verification
    void withdrawFromAccount(long long accNum, double amount) {
        Account* acc = findAccount(accNum);
        if (acc) {
            string enteredPin;
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (enteredPin == acc->getPin()) {
                acc->withdraw(amount);
            } else {
                cout << "Incorrect PIN. Access denied." << endl;
            }
        } else {
            cout << "Account not found." << endl;
        }
    }

    // Check balance with PIN verification
    void checkBalance(long long accNum) {
        Account* acc = findAccount(accNum);
        if (acc) {
            string enteredPin;
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (enteredPin == acc->getPin()) {
                cout << "Balance: $" << fixed << setprecision(2) << acc->getBalance() << endl;
            } else {
                cout << "Incorrect PIN. Access denied." << endl;
            }
        } else {
            cout << "Account not found." << endl;
        }
    }

    // Display account details with PIN verification
    void displayAccount(long long accNum) {
        Account* acc = findAccount(accNum);
        if (acc) {
            string enteredPin;
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (enteredPin == acc->getPin()) {
                acc->display();
            } else {
                cout << "Incorrect PIN. Access denied." << endl;
            }
        } else {
            cout << "Account not found." << endl;
        }
    }
};

// Main function with menu
int main() {
    Bank bank;
    int choice;
    string name, pin;
    long long accNum;
    double amount;

    cout << "Welcome to the Bank Management System" << endl;

    while (true) {
        cout << "\nMenu:" << endl;
        cout << "1. Create Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. Display Account Details" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter account holder name: ";
                cin.ignore();  // To handle newline after cin
                getline(cin, name);
                cout << "Enter PIN (4 digits): ";
                cin >> pin;
                bank.createAccount(name, pin);
                break;
            case 2:
                cout << "Enter account number: ";
                cin >> accNum;
                cout << "Enter deposit amount: ";
                cin >> amount;
                bank.depositToAccount(accNum, amount);
                break;
            case 3:
                cout << "Enter account number: ";
                cin >> accNum;
                cout << "Enter withdrawal amount: ";
                cin >> amount;
                bank.withdrawFromAccount(accNum, amount);
                break;
            case 4:
                cout << "Enter account number: ";
                cin >> accNum;
                bank.checkBalance(accNum);
                break;
            case 5:
                cout << "Enter account number: ";
                cin >> accNum;
                bank.displayAccount(accNum);
                break;
            case 6:
                cout << "Exiting system. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}
