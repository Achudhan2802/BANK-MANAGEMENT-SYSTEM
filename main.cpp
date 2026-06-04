#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    double balance;

public:
    // Constructor
    BankAccount(string accNum, string accName, double initBalance) {
        accountNumber = accNum;
        accountHolderName = accName;
        balance = initBalance;
    }

    // Default Constructor
    BankAccount() {
        accountNumber = "";
        accountHolderName = "";
        balance = 0.0;
    }

    // Deposit
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\nRs." << amount
                 << " deposited successfully.";
            cout << "\nNew Balance = Rs." << balance << endl;
        } else {
            cout << "Invalid amount!\n";
        }
    }

    // Withdraw
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "\nRs." << amount
                 << " withdrawn successfully.";
            cout << "\nNew Balance = Rs." << balance << endl;
        } else if (amount > balance) {
            cout << "Insufficient Balance!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    // Check Balance
    void checkBalance() const {
        cout << "\nCurrent Balance = Rs." << balance << endl;
    }

    // Save Account
    void saveToFile() {
        ofstream file(accountNumber + ".txt");

        if (file.is_open()) {
            file << accountNumber << endl;
            file << accountHolderName << endl;
            file << balance << endl;

            file.close();

            cout << "\nAccount saved successfully in "
                 << accountNumber << ".txt\n";
        } else {
            cout << "Error saving account!\n";
        }
    }

    // Load Account
    static BankAccount loadFromFile(string accNum) {
        ifstream file(accNum + ".txt");

        string loadedAccNum;
        string accName;
        double bal;

        if (file.is_open()) {
            getline(file, loadedAccNum);
            getline(file, accName);
            file >> bal;

            file.close();

            cout << "\nExisting account loaded successfully.\n";

            return BankAccount(
                loadedAccNum,
                accName,
                bal
            );
        }

        return BankAccount();
    }

    bool isValid() const {
        return !accountNumber.empty();
    }

    string getAccountNumber() const {
        return accountNumber;
    }
};

int main() {

    string accNum;

    cout << "=====================================\n";
    cout << "     BANK MANAGEMENT SYSTEM\n";
    cout << "=====================================\n";

    cout << "Enter Account Number: ";
    cin >> accNum;

    BankAccount account =
        BankAccount::loadFromFile(accNum);

    // Create account if not found
    if (!account.isValid()) {

        string accName;
        double initialBalance;

        cout << "\nAccount not found.\n";
        cout << "Creating New Account...\n";

        cin.ignore();

        cout << "Enter Account Holder Name: ";
        getline(cin, accName);

        cout << "Enter Initial Balance: Rs.";
        cin >> initialBalance;

        account = BankAccount(
            accNum,
            accName,
            initialBalance
        );

        cout << "\nAccount created successfully!\n";
    }

    int choice;

    do {

        cout << "\n=====================================\n";
        cout << "Current Account : "
             << account.getAccountNumber() << endl;
        cout << "=====================================\n";

        cout << "1. Deposit Amount\n";
        cout << "2. Withdraw Amount\n";
        cout << "3. Check Balance\n";
        cout << "4. Save Account\n";
        cout << "5. Switch Account\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            double amount;

            cout << "Enter Amount to Deposit: Rs.";
            cin >> amount;

            account.deposit(amount);
            break;
        }

        case 2: {
            double amount;

            cout << "Enter Amount to Withdraw: Rs.";
            cin >> amount;

            account.withdraw(amount);
            break;
        }

        case 3:
            account.checkBalance();
            break;

        case 4:
            account.saveToFile();
            break;

        case 5: {

            string newAccNum;

            cout << "\nEnter Another Account Number: ";
            cin >> newAccNum;

            account =
                BankAccount::loadFromFile(newAccNum);

            if (!account.isValid()) {

                string accName;
                double initialBalance;

                cout << "\nAccount not found.\n";
                cout << "Creating New Account...\n";

                cin.ignore();

                cout << "Enter Account Holder Name: ";
                getline(cin, accName);

                cout << "Enter Initial Balance: Rs.";
                cin >> initialBalance;

                account = BankAccount(
                    newAccNum,
                    accName,
                    initialBalance
                );
            }

            cout << "\nAccount switched successfully!\n";
            break;
        }

        case 6:
            cout << "\nThank you for using the system.\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
