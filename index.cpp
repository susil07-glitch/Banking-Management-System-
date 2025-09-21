// === BANK MANAGEMENT SYSTEM WITH LOGIN, ADMIN/USER MODE, HISTORY ===
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

struct Transaction {
    string type;
    double amount;
    string date;
};

class BankAccount {
public:
    int accountNumber;
    string name;
    double balance;
    string password;

    void createAccount() {
        cout << "\nEnter Account Number: "; cin >> accountNumber;
        cin.ignore();
        cout << "Enter Name: "; getline(cin, name);
        cout << "Set Password: "; cin >> password;
        cout << "Initial Deposit: Rs. "; cin >> balance;
    }

    void display() {
        cout << "\nAccount: " << accountNumber << ", Name: " << name << ", Balance: Rs. " << balance << endl;
    }
};

// === UTILITY ===
string currentDateTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string str(dt);
    str.pop_back(); // remove newline
    return str;
}

void logTransaction(int accNo, string type, double amount) {
    string filename = "tx_" + to_string(accNo) + ".dat";
    ofstream file(filename, ios::app);
    file << type << "," << amount << "," << currentDateTime() << "\n";
    file.close();
}

void showMiniStatement(int accNo) {
    string filename = "tx_" + to_string(accNo) + ".dat";
    ifstream file(filename);
    vector<string> lines;
    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    file.close();

    cout << "\n--- Mini Statement ---\n";
    int start = max(0, (int)lines.size() - 5);
    for (int i = start; i < lines.size(); ++i) {
        cout << lines[i] << endl;
    }
}

// === LOGIN ===
bool login(string role, int &loggedInAccNo) {
    string user, pass;
    cout << "\nEnter " << role << " Username: "; cin >> user;
    cout << "Enter Password: "; cin >> pass;

    if (role == "admin") {
        return (user == "admin" && pass == "admin123");
    } else {
        ifstream file("bank.dat", ios::binary);
        BankAccount acc;
        while (file.read((char*)&acc, sizeof(BankAccount))) {
            if (acc.accountNumber == stoi(user) && acc.password == pass) {
                loggedInAccNo = acc.accountNumber;
                return true;
            }
        }
        file.close();
        return false;
    }
}

// === FILE HANDLING ===
void saveAccount(BankAccount &acc) {
    ofstream file("bank.dat", ios::binary | ios::app);
    file.write((char*)&acc, sizeof(BankAccount));
    file.close();
}

bool updateAccount(int accNo, double amount, bool isDeposit) {
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    BankAccount acc;
    bool found = false;
    while (file.read((char*)&acc, sizeof(BankAccount))) {
        if (acc.accountNumber == accNo) {
            found = true;
            file.seekp(-sizeof(BankAccount), ios::cur);
            if (isDeposit) acc.balance += amount;
            else {
                if (acc.balance >= amount) acc.balance -= amount;
                else {
                    cout << "\nInsufficient funds!";
                    return false;
                }
            }
            file.write((char*)&acc, sizeof(BankAccount));
            logTransaction(accNo, isDeposit ? "Deposit" : "Withdraw", amount);
            break;
        }
    }
    file.close();
    return found;
}

void viewAccount(int accNo) {
    ifstream file("bank.dat", ios::binary);
    BankAccount acc;
    while (file.read((char*)&acc, sizeof(BankAccount))) {
        if (acc.accountNumber == accNo) {
            acc.display();
            file.close();
            return;
        }
    }
    cout << "\nAccount not found!";
    file.close();
}

void deleteAccount(int accNo) {
    ifstream inFile("bank.dat", ios::binary);
    ofstream outFile("temp.dat", ios::binary);
    BankAccount acc;
    while (inFile.read((char*)&acc, sizeof(BankAccount))) {
        if (acc.accountNumber != accNo) {
            outFile.write((char*)&acc, sizeof(BankAccount));
        }
    }
    inFile.close();
    outFile.close();
    remove("bank.dat");
    rename("temp.dat", "bank.dat");
    cout << "\nAccount deleted.";
}

// === MENUS ===
void adminMenu() {
    int ch, accNo;
    do {
        cout << "\n\n--- Admin Menu ---\n";
        cout << "1. Create New Account\n2. View Account\n3. Delete Account\n4. Logout\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            BankAccount acc;
            acc.createAccount();
            saveAccount(acc);
        } else if (ch == 2) {
            cout << "Enter Account Number: "; cin >> accNo;
            viewAccount(accNo);
        } else if (ch == 3) {
            cout << "Enter Account Number to delete: "; cin >> accNo;
            deleteAccount(accNo);
        }
    } while (ch != 4);
}

void userMenu(int accNo) {
    int ch;
    double amt;
    do {
        cout << "\n\n--- User Menu ---\n";
        cout << "1. View Account\n2. Deposit\n3. Withdraw\n4. Mini Statement\n5. Logout\nChoice: ";
        cin >> ch;
        switch (ch) {
            case 1: viewAccount(accNo); break;
            case 2:
                cout << "Amount to deposit: "; cin >> amt;
                updateAccount(accNo, amt, true);
                break;
            case 3:
                cout << "Amount to withdraw: "; cin >> amt;
                updateAccount(accNo, amt, false);
                break;
            case 4:
                showMiniStatement(accNo);
                break;
        }
    } while (ch != 5);
}

int main() {
    int roleChoice, loggedInAccNo = 0;
    while (true) {
        cout << "\n\n*** Welcome to CLI Bank System ***\n";
        cout << "1. Admin Login\n2. User Login\n3. Exit\nChoice: ";
        cin >> roleChoice;
        if (roleChoice == 1) {
            if (login("admin", loggedInAccNo)) adminMenu();
            else cout << "\nInvalid admin credentials!";
        } else if (roleChoice == 2) {
            if (login("user", loggedInAccNo)) userMenu(loggedInAccNo);
            else cout << "\nInvalid user credentials!";
        } else if (roleChoice == 3) break;
        else cout << "Invalid choice!";
    }
    return 0;
}
