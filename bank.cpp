#include <iostream>
#include <string>
using namespace std;
class Account {
protected:
    string name;
    int accountNumber;
    double balance;

public:
    Account(string n, int accNo, double bal) {
        name = n;
        accountNumber = accNo;
        balance = bal;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount deposited successfully.\n";
        } else {
            cout << "Invalid deposit amount.\n";
        }
    }

    void checkBalance() {
        cout << "Account Holder: " << name << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Current Balance: Rs." << balance << endl;
    }

    virtual void withdraw(double amount) {
        cout << "Withdrawal feature not available for base account.\n";
    }
};

class Saving_Account : public Account {
    double interestRate;

public:
    Saving_Account(string n, int accNo, double bal, double rate) : Account(n, accNo, bal) {
        interestRate = rate;
    }

    void withdraw(double amount) override {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Rs." << amount << " withdrawn successfully from Saving Account.\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
    }

    void addInterest() {
        double interest = (balance * interestRate) / 100;
        balance += interest;
        cout << "Interest of Rs." << interest << " added to Saving Account.\n";
    }
};

class Current_Account : public Account {
    double overdraftLimit;

public:
    Current_Account(string n, int accNo, double bal, double limit)
        : Account(n, accNo, bal) {
        overdraftLimit = limit;
    }

    void withdraw(double amount) override {
        if (amount > 0 && amount <= (balance + overdraftLimit)) {
            balance -= amount;
            cout << "Rs." << amount << " withdrawn successfully from Current Account.\n";
        } else {
            cout << "Withdrawal amount exceeds overdraft limit.\n";
        }
    }
};

int main() {
    cout << "------ Bank Account Management System ------\n\n";

    Saving_Account s1("Aman", 1001, 5000.0, 3.5);
    Current_Account c1("Abhishek", 2001, 10000.0, 2000.0);

    int choice;
    double amount;

    while (true) {
        cout << "\nSelect Account Type:\n1. Saving Account\n2. Current Account\n3. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 3) break;

        if (choice == 1) {
            cout << "\n--- Saving Account Menu ---\n";
            cout << "1. Deposit\n2. Withdraw\n3. Check Balance\n4. Add Interest\nEnter choice: ";
            int opt;
            cin >> opt;

            switch (opt) {
            case 1:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                s1.deposit(amount);
                break;
            case 2:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                s1.withdraw(amount);
                break;
            case 3:
                s1.checkBalance();
                break;
            case 4:
                s1.addInterest();
                break;
            default:
                cout << "Invalid choice!\n";
            }
        } else if (choice == 2) {
            cout << "\n--- Current Account Menu ---\n";
            cout << "1. Deposit\n2. Withdraw\n3. Check Balance\nEnter choice: ";
            int opt;
            cin >> opt;

            switch (opt) {
            case 1:
                cout << "Enter amount to deposit: ";
                cin >> amount;
                c1.deposit(amount);
                break;
            case 2:
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                c1.withdraw(amount);
                break;
            case 3:
                c1.checkBalance();
                break;
            default:
                cout << "Invalid choice!\n";
            }
        } else {
            cout << "Invalid account type!\n";
        }
    }

    cout << "\nThank you for using our Bank Management System!\n";
    return 0;
}
