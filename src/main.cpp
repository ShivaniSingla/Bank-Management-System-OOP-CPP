#include <iostream>
#include<fstream>
#include<time.h>
using namespace std;

class User {
public:
    int userID;
    string name, email, password;

    void showDetails() {
        cout << "ID: " << userID << ", Name: " << name << ", Email: " << email << endl;
    }

    virtual ~User() = 0; 
};
User::~User() {}

class Admin : public User {
public:
    void addAdmin(string n, string e, string p) {
        srand(time(0));
        userID = rand() % 10000 + 1;
        name = n;
        email = e;
        password = p;
        saveToFile();
        cout << "Admin registered successfully!\n";
    }

    void saveToFile() {
        ofstream fout("data/admin.txt", ios::app);
        fout << userID << " " << name << " " << email << " " << password << "\n";
        fout.close();
    }

    static bool login(string email, string pass, Admin &admin) {
        ifstream fin("data/admin.txt");
        if (!fin) return false;
        while (fin >> admin.userID >> admin.name >> admin.email >> admin.password) {
            if (admin.email == email && admin.password == pass) {
                fin.close();
                return true;
            }
        }
        fin.close();
        return false;
    }
};

class Customer : public User {
public:
    void registerCustomer(string n, string e, string p) {
        srand(time(0));
        userID = rand() % 10000 + 10000;
        name = n;
        email = e;
        password = p;
        saveToFile();
        cout << "Customer registered successfully!\n";
    }

    void saveToFile() {
        ofstream fout("data/customers.txt", ios::app);
        fout << userID << " " << name << " " << email << " " << password << "\n";
        fout.close();
    }

    static bool login(string email, string pass, Customer &cust) {
        ifstream fin("data/customers.txt");
        if (!fin) return false;
        while (fin >> cust.userID >> cust.name >> cust.email >> cust.password) {
            if (cust.email == email && cust.password == pass) {
                fin.close();
                return true;
            }
        }
        fin.close();
        return false;
    }
};

class Account {
public:
    int accountID;
    int ownerID;
    string accountType;
    double balance;

    Account() {}
    Account(int owner, string type) {
        srand(time(0));
        accountID = rand() % 100000 + 1;
        ownerID = owner;
        accountType = type;
        balance = 0.0;
        saveAccount();
        cout << "Account created successfully! Account ID: " << accountID << endl;
    }

    void saveAccount() {
        ofstream fout("data/accounts.txt", ios::app);
        fout << accountID << " " << ownerID << " " << accountType << " " << balance << "\n";
        fout.close();
    }

    void updateAccount() {
        ifstream fin("data/accounts.txt");
        ofstream temp("data/temp.txt");

        int id, owner;
        string type;
        double bal;

        while (fin >> id >> owner >> type >> bal) {
            if (id == accountID) {
                temp << accountID << " " << ownerID << " " << accountType << " " << balance << "\n";
            } else {
                temp << id << " " << owner << " " << type << " " << bal << "\n";
            }
        }

        fin.close();
        temp.close();

        remove("data/accounts.txt");
        rename("data/temp.txt", "data/accounts.txt");
    }

    void deposit(double amt) {
        balance += amt;
        cout << "Deposited Rs. " << amt << ", New Balance: Rs. " << balance << endl;
        updateAccount();
    }

    void withdraw(double amt) {
        if (amt > balance) {
            cout << "Insufficient balance!\n";
            return;
        }
        balance -= amt;
        cout << "Withdrawn Rs. " << amt << ", New Balance: Rs. " << balance << endl;
        updateAccount();
    }

    static bool loadAccount(int id, Account &acc) {
        ifstream fin("data/accounts.txt");
        if (!fin) return false;

        while (fin >> acc.accountID >> acc.ownerID >> acc.accountType >> acc.balance) {
            if (acc.ownerID == id) {
                fin.close();
                return true;
            }
        }
        fin.close();
        return false;
    }
};

class Transaction {
public:
    int fromAcc;
    int toAcc;
    double amount;

    Transaction(int f, int t, double amt) {
        fromAcc = f;
        toAcc = t;
        amount = amt;
        saveToFile();
        cout << "Transaction of Rs. " << amt << " completed!\n";
    }

    void saveToFile() {
        ofstream fout("data/transactions.txt", ios::app);
        fout << fromAcc << " " << toAcc << " " << amount << "\n";
        fout.close();
    }
};


int main() {
    cout << "===== BANK MANAGEMENT SYSTEM =====\n";
    int role;
    cout << "Enter 1 for Admin, 2 for Customer: ";
    cin >> role;

    if (role == 1) {
        int ch;
        cout << "1. New Admin Registration\n2. Existing Admin Login\nEnter: ";
        cin >> ch;

        if (ch == 1) {
            Admin a;
            string n, e, p;
            cout << "Enter Name: "; 
            cin >> n;
            cout << "Enter Email: "; 
            cin >> e;
            cout << "Enter Password: "; 
            cin >> p;
            a.addAdmin(n, e, p);
            while (true) {
                cout << "\n1. Register Customer\n2. View Customers\n0. Logout\nEnter: ";
                cin >> ch;
                if (ch == 0) break;
                if (ch == 1) {
                    Customer c;
                    string n, e, p;
                    cout << "Enter Name: "; 
                    cin >> n;
                    cout << "Enter Email: "; 
                    cin >> e;
                    cout << "Enter Password: "; 
                    cin >> p;
                    c.registerCustomer(n, e, p);
                }  else if (ch == 2) {
                    ifstream fin("data/customers.txt");
                    if (!fin) { 
                        cout << "No customers found.\n"; continue;
                    }
                    Customer c;
                    while (fin >> c.userID >> c.name >> c.email >> c.password)
                        c.showDetails(), cout << "-----------------\n";
                    fin.close();
                }
            }
        }  else if (ch == 2) {
            string e, p;
            cout << "Enter Email: "; 
            cin >> e;
            cout << "Enter Password: "; 
            cin >> p;
            Admin a;

            if (Admin::login(e, p, a)) {
                cout << "\nWelcome, " << a.name << "!\n";
                while (true) {
                    cout << "\n1. Register Customer\n2. View Customers\n0. Logout\nEnter: ";
                    cin >> ch;
                    if (ch == 0) break;
                    if (ch == 1) {
                        Customer c;
                        string n, e, p;
                        cout << "Enter Name: "; 
                        cin >> n;
                        cout << "Enter Email: "; 
                        cin >> e;
                        cout << "Enter Password: "; 
                        cin >> p;
                        c.registerCustomer(n, e, p);
                    }  else if (ch == 2) {
                        ifstream fin("data/customers.txt");
                        if (!fin) { 
                            cout << "No customers found.\n"; continue;
                        }
                        Customer c;
                        while (fin >> c.userID >> c.name >> c.email >> c.password)
                            c.showDetails(), cout << "-----------------\n";
                        fin.close();
                    }
                }
            }  else cout << "Invalid login!\n";
        }
    }

    else if (role == 2) {
        int ch;
        cout << "1. New Registration\n2. Existing Login\nEnter: ";
        cin >> ch;

        if (ch == 1) {
            Customer c;
            string n, e, p;
            cout << "Enter Name: "; 
            cin >> n;
            cout << "Enter Email: "; 
            cin >> e;
            cout << "Enter Password: "; 
            cin >> p;
            c.registerCustomer(n, e, p);
            cout << "Create an account? (1 = Yes / 0 = No): ";
            cin >> ch;
            if (ch == 1) {
                string type;
                cout << "Enter Account Type (Savings/Checking): ";
                cin >> type;
                Account acc(c.userID, type);

                while (true) {
                    cout << "\n1. Deposit\n2. Withdraw\n3. Transfer\n4. Check Balance\n0. Exit\nEnter: ";
                    cin >> ch;
                    if (ch == 0) break;
                    if (ch == 1) {
                        double amt; cout << "Enter amount: "; 
                        cin >> amt; 
                        acc.deposit(amt);
                    }  else if (ch == 2) {
                        double amt; cout << "Enter amount: "; 
                        cin >> amt; 
                        acc.withdraw(amt);
                    }  else if (ch == 3) {
                        int toAcc; double amt;
                        cout << "Enter recipient Account ID: "; 
                        cin >> toAcc;
                        cout << "Enter amount: "; 
                        cin >> amt;
                        if (amt > acc.balance) {
                            cout << "Insufficient balance!\n";
                            continue;
                        }
                        Transaction t(acc.accountID, toAcc, amt);
                    }  else if (ch == 4) {
                        cout << "Current Balance: " << acc.balance << endl;
                    }
                }
            }
        }
        else if (ch == 2) {
            string e, p;
            cout << "Enter Email: "; 
            cin >> e;
            cout << "Enter Password: "; 
            cin >> p;
            Customer c;
            if (Customer::login(e, p, c)) {
                cout << "\nWelcome, " << c.name << "!\n";
                Account acc;
                if (!Account::loadAccount(c.userID, acc)) {
                    cout << "No account found. Create one first.\n";
                    string type;
                    cout << "Enter Account Type (Savings/Checking): ";
                    cin >> type;
                    acc = Account(c.userID, type);
                }
                while (true) {
                    cout << "\n1. Deposit\n2. Withdraw\n3. Transfer\n4. Check Balance\n0. Exit\nEnter: ";
                    cin >> ch;
                    if (ch == 0) break;
                    if (ch == 1) {
                        double amt; cout << "Enter amount: "; 
                        cin >> amt; 
                        acc.deposit(amt);
                    }  else if (ch == 2) {
                        double amt; cout << "Enter amount: "; 
                        cin >> amt; 
                        acc.withdraw(amt);
                    }  else if (ch == 3) {
                        int toAcc; double amt;
                        cout << "Enter recipient Account ID: "; 
                        cin >> toAcc;
                        cout << "Enter amount: "; 
                        cin >> amt;
                        if (amt > acc.balance) {
                            cout << "Insufficient balance!\n";
                            continue;
                        }
                        Transaction t(acc.accountID, toAcc, amt);
                    }  else if (ch == 4) {
                        cout << "Current Balance: " << acc.balance << endl;
                    }
                }
            }  else cout << "Invalid login!\n";
        }
    }

    cout << "\nExiting system. Data saved.\n";
    return 0;
}