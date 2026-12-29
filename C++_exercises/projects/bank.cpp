
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include <ctime>
#include <algorithm>
#include <stdexcept>

using namespace std;

// ================================================
// BANK OPERATING SYSTEM
// Version: 1.0
// Language: C++17
// ================================================


// ================================================
// 1. TRANSACTION CLASS
// ================================================

class Transaction {

private:

    string transactionID;
    string transactionType;
    string accountNumber;
    string description;

    double amount;
    double balanceAfter;

    string timestamp;

public:

    Transaction(
        string id,
        string type,
        string account,
        double value,
        double balance,
        string details
    ) {

        transactionID = id;
        transactionType = type;
        accountNumber = account;
        amount = value;
        balanceAfter = balance;
        description = details;

        time_t now = time(nullptr);

        timestamp = ctime(&now);

        if (!timestamp.empty() &&
            timestamp.back() == '\n') {

            timestamp.pop_back();
        }
    }


    string getID() const {
        return transactionID;
    }


    string getType() const {
        return transactionType;
    }


    string getAccountNumber() const {
        return accountNumber;
    }


    double getAmount() const {
        return amount;
    }


    double getBalanceAfter() const {
        return balanceAfter;
    }


    string getDescription() const {
        return description;
    }


    string getTimestamp() const {
        return timestamp;
    }


    void display() const {

        cout << left
             << setw(15) << transactionID
             << setw(15) << transactionType
             << setw(15) << accountNumber
             << setw(12) << fixed
             << setprecision(2) << amount
             << setw(12) << balanceAfter
             << timestamp << endl;
    }


    string serialize() const {

        stringstream ss;

        ss << quoted(transactionID) << " "
           << quoted(transactionType) << " "
           << quoted(accountNumber) << " "
           << amount << " "
           << balanceAfter << " "
           << quoted(description) << " "
           << quoted(timestamp);

        return ss.str();
    }


    static Transaction deserialize(string line) {

        stringstream ss(line);

        string id;
        string type;
        string account;
        string description;
        string timestamp;

        double amount;
        double balance;

        ss >> quoted(id)
           >> quoted(type)
           >> quoted(account)
           >> amount
           >> balance
           >> quoted(description)
           >> quoted(timestamp);

        Transaction transaction(
            id,
            type,
            account,
            amount,
            balance,
            description
        );

        transaction.timestamp = timestamp;

        return transaction;
    }

};


// ================================================
// 2. CUSTOMER CLASS
// ================================================

class Customer {

private:

    string customerID;
    string fullName;
    string phoneNumber;
    string email;
    string address;

public:

    Customer() = default;


    Customer(
        string id,
        string name,
        string phone,
        string mail,
        string location
    ) {

        customerID = id;
        fullName = name;
        phoneNumber = phone;
        email = mail;
        address = location;
    }


    string getID() const {
        return customerID;
    }


    string getName() const {
        return fullName;
    }


    string getPhone() const {
        return phoneNumber;
    }


    string getEmail() const {
        return email;
    }


    string getAddress() const {
        return address;
    }


    void display() const {

        cout << "\nCUSTOMER INFORMATION\n";

        cout << "Customer ID: " << customerID << endl;

        cout << "Full Name: " << fullName << endl;

        cout << "Phone: " << phoneNumber << endl;

        cout << "Email: " << email << endl;

        cout << "Address: " << address << endl;
    }


    string serialize() const {

        stringstream ss;

        ss << quoted(customerID) << " "
           << quoted(fullName) << " "
           << quoted(phoneNumber) << " "
           << quoted(email) << " "
           << quoted(address);

        return ss.str();
    }


    static Customer deserialize(string line) {

        stringstream ss(line);

        string id;
        string name;
        string phone;
        string email;
        string address;

        ss >> quoted(id)
           >> quoted(name)
           >> quoted(phone)
           >> quoted(email)
           >> quoted(address);

        return Customer(
            id,
            name,
            phone,
            email,
            address
        );
    }

};


// ================================================
// 3. BANK ACCOUNT CLASS
// ================================================

class BankAccount {

private:

    string accountNumber;

    string customerID;

    string accountType;

    double balance;

    bool frozen;

    bool closed;

public:

    BankAccount() = default;


    BankAccount(
        string number,
        string customer,
        string type,
        double initialBalance
    ) {

        accountNumber = number;

        customerID = customer;

        accountType = type;

        balance = initialBalance;

        frozen = false;

        closed = false;
    }


    string getAccountNumber() const {
        return accountNumber;
    }


    string getCustomerID() const {
        return customerID;
    }


    string getAccountType() const {
        return accountType;
    }


    double getBalance() const {
        return balance;
    }


    bool isFrozen() const {
        return frozen;
    }


    bool isClosed() const {
        return closed;
    }


    bool deposit(double amount) {

        if (frozen || closed) {
            return false;
        }

        if (amount <= 0) {
            return false;
        }

        if (amount > 1000000000.0 - balance) {
            return false;
        }

        balance += amount;

        return true;
    }


    bool withdraw(double amount) {

        if (frozen || closed) {
            return false;
        }

        if (amount <= 0) {
            return false;
        }

        if (amount > balance) {
            return false;
        }

        balance -= amount;

        return true;
    }


    void freeze() {
        frozen = true;
    }


    void unfreeze() {
        frozen = false;
    }


    void close() {

        if (balance == 0) {
            closed = true;
        }
    }


    void display() const {

        cout << "\nACCOUNT INFORMATION\n";

        cout << "Account Number: "
             << accountNumber << endl;

        cout << "Customer ID: "
             << customerID << endl;

        cout << "Account Type: "
             << accountType << endl;

        cout << "Balance: KES "
             << fixed << setprecision(2)
             << balance << endl;

        cout << "Status: ";

        if (closed) {
            cout << "CLOSED";
        }

        else if (frozen) {
            cout << "FROZEN";
        }

        else {
            cout << "ACTIVE";
        }

        cout << endl;
    }


    string serialize() const {

        stringstream ss;

        ss << quoted(accountNumber) << " "
           << quoted(customerID) << " "
           << quoted(accountType) << " "
           << balance << " "
           << frozen << " "
           << closed;

        return ss.str();
    }


    static BankAccount deserialize(string line) {

        stringstream ss(line);

        string number;
        string customer;
        string type;

        double balance;

        bool frozen;
        bool closed;

        ss >> quoted(number)
           >> quoted(customer)
           >> quoted(type)
           >> balance
           >> frozen
           >> closed;

        BankAccount account(
            number,
            customer,
            type,
            balance
        );

        if (frozen) {
            account.freeze();
        }

        if (closed) {
            account.closed = true;
        }

        return account;
    }


    friend class Bank;

};


// ================================================
// 4. BANK MANAGEMENT CLASS
// ================================================

class Bank {

private:

    string bankName;

    vector<Customer> customers;

    vector<BankAccount> accounts;

    vector<Transaction> transactions;

    int nextCustomerID;

    int nextAccountID;

    int nextTransactionID;


    // --------------------------------------------
    // GENERATE CUSTOMER ID
    // --------------------------------------------

    string generateCustomerID() {

        stringstream ss;

        ss << "CUS"
           << setw(5)
           << setfill('0')
           << nextCustomerID++;

        return ss.str();
    }


    // --------------------------------------------
    // GENERATE ACCOUNT NUMBER
    // --------------------------------------------

    string generateAccountNumber() {

        stringstream ss;

        ss << "100"
           << setw(7)
           << setfill('0')
           << nextAccountID++;

        return ss.str();
    }


    // --------------------------------------------
    // GENERATE TRANSACTION ID
    // --------------------------------------------

    string generateTransactionID() {

        stringstream ss;

        ss << "TRX"
           << setw(7)
           << setfill('0')
           << nextTransactionID++;

        return ss.str();
    }


    // --------------------------------------------
    // FIND ACCOUNT
    // --------------------------------------------

    BankAccount* findAccount(string number) {

        for (auto& account : accounts) {

            if (account.getAccountNumber() == number) {

                return &account;
            }
        }

        return nullptr;
    }


    // --------------------------------------------
    // FIND CUSTOMER
    // --------------------------------------------

    Customer* findCustomer(string id) {

        for (auto& customer : customers) {

            if (customer.getID() == id) {

                return &customer;
            }
        }

        return nullptr;
    }


    // --------------------------------------------
    // RECORD TRANSACTION
    // --------------------------------------------

    void recordTransaction(
        string type,
        string account,
        double amount,
        double balance,
        string description
    ) {

        Transaction transaction(
            generateTransactionID(),
            type,
            account,
            amount,
            balance,
            description
        );

        transactions.push_back(transaction);

        saveTransactions();
    }


public:

    // --------------------------------------------
    // BANK CONSTRUCTOR
    // --------------------------------------------

    Bank(string name) {

        bankName = name;

        nextCustomerID = 1;

        nextAccountID = 1;

        nextTransactionID = 1;

        loadData();
    }


    // --------------------------------------------
    // REGISTER CUSTOMER
    // --------------------------------------------

    void registerCustomer() {

        string name;
        string phone;
        string email;
        string address;

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        cout << "\nENTER CUSTOMER DETAILS\n";

        cout << "Full Name: ";
        getline(cin, name);

        cout << "Phone Number: ";
        getline(cin, phone);

        cout << "Email Address: ";
        getline(cin, email);

        cout << "Address: ";
        getline(cin, address);


        if (name.empty() ||
            phone.empty() ||
            email.empty() ||
            address.empty()) {

            cout << "\nAll fields are required.\n";

            return;
        }


        for (const auto& customer : customers) {

            if (customer.getEmail() == email ||
                customer.getPhone() == phone) {

                cout << "\nCustomer already exists.\n";

                return;
            }
        }


        string id = generateCustomerID();


        Customer customer(
            id,
            name,
            phone,
            email,
            address
        );


        customers.push_back(customer);

        saveCustomers();


        cout << "\nCUSTOMER REGISTERED SUCCESSFULLY!\n";

        cout << "Customer ID: " << id << endl;
    }


    // --------------------------------------------
    // CREATE BANK ACCOUNT
    // --------------------------------------------

    void createAccount() {

        string customerID;

        cout << "\nENTER CUSTOMER ID: ";

        cin >> customerID;


        Customer* customer = findCustomer(customerID);


        if (customer == nullptr) {

            cout << "\nCustomer not found.\n";

            return;
        }


        cout << "\nSELECT ACCOUNT TYPE\n";

        cout << "1. Savings Account\n";

        cout << "2. Current Account\n";


        int choice;

        cout << "Choice: ";

        if (!(cin >> choice)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid input.\n";

            return;
        }


        string type;


        if (choice == 1) {

            type = "Savings";
        }

        else if (choice == 2) {

            type = "Current";
        }

        else {

            cout << "\nInvalid account type.\n";

            return;
        }


        double initialDeposit;

        cout << "\nInitial Deposit (KES): ";


        if (!(cin >> initialDeposit)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid amount.\n";

            return;
        }


        if (initialDeposit < 0) {

            cout << "\nInvalid deposit.\n";

            return;
        }


        string accountNumber = generateAccountNumber();


        BankAccount account(
            accountNumber,
            customerID,
            type,
            initialDeposit
        );


        accounts.push_back(account);


        if (initialDeposit > 0) {

            recordTransaction(
                "DEPOSIT",
                accountNumber,
                initialDeposit,
                initialDeposit,
                "Initial account deposit"
            );
        }


        saveAccounts();


        cout << "\nACCOUNT CREATED SUCCESSFULLY!\n";

        cout << "Account Number: "
             << accountNumber << endl;

        cout << "Account Type: "
             << type << endl;

        cout << "Initial Balance: KES "
             << fixed << setprecision(2)
             << initialDeposit << endl;
    }


    // --------------------------------------------
    // DEPOSIT MONEY
    // --------------------------------------------

    void depositMoney() {

        string number;

        double amount;


        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        if (account->isClosed() ||
            account->isFrozen()) {

            cout << "\nAccount is not active.\n";

            return;
        }


        cout << "Amount to deposit: KES ";


        if (!(cin >> amount)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid amount.\n";

            return;
        }


        if (account->deposit(amount)) {

            recordTransaction(
                "DEPOSIT",
                number,
                amount,
                account->getBalance(),
                "Cash deposit"
            );

            saveAccounts();


            cout << "\nDEPOSIT SUCCESSFUL!\n";

            cout << "New Balance: KES "
                 << account->getBalance() << endl;
        }

        else {

            cout << "\nDEPOSIT FAILED.\n";
        }
    }


    // --------------------------------------------
    // WITHDRAW MONEY
    // --------------------------------------------

    void withdrawMoney() {

        string number;

        double amount;


        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        if (account->isClosed() ||
            account->isFrozen()) {

            cout << "\nAccount is not active.\n";

            return;
        }


        cout << "Amount to withdraw: KES ";


        if (!(cin >> amount)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid amount.\n";

            return;
        }


        if (account->withdraw(amount)) {

            recordTransaction(
                "WITHDRAWAL",
                number,
                amount,
                account->getBalance(),
                "Cash withdrawal"
            );

            saveAccounts();


            cout << "\nWITHDRAWAL SUCCESSFUL!\n";

            cout << "Remaining Balance: KES "
                 << account->getBalance() << endl;
        }

        else {

            cout << "\nWITHDRAWAL FAILED.\n";

            cout << "Check your balance and account status.\n";
        }
    }


    // --------------------------------------------
    // TRANSFER MONEY
    // --------------------------------------------

    void transferMoney() {

        string senderNumber;

        string receiverNumber;

        double amount;


        cout << "\nSENDER ACCOUNT NUMBER: ";

        cin >> senderNumber;


        cout << "RECEIVER ACCOUNT NUMBER: ";

        cin >> receiverNumber;


        if (senderNumber == receiverNumber) {

            cout << "\nCannot transfer to the same account.\n";

            return;
        }


        BankAccount* sender = findAccount(senderNumber);

        BankAccount* receiver = findAccount(receiverNumber);


        if (sender == nullptr ||
            receiver == nullptr) {

            cout << "\nOne or both accounts were not found.\n";

            return;
        }


        if (sender->isFrozen() ||
            sender->isClosed() ||
            receiver->isFrozen() ||
            receiver->isClosed()) {

            cout << "\nOne or both accounts are inactive.\n";

            return;
        }


        cout << "Amount to transfer: KES ";


        if (!(cin >> amount)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            cout << "Invalid amount.\n";

            return;
        }


        if (amount <= 0) {

            cout << "\nInvalid transfer amount.\n";

            return;
        }


        if (amount > sender->getBalance()) {

            cout << "\nInsufficient funds.\n";

            return;
        }


        if (amount > 1000000000.0 - receiver->getBalance()) {

            cout << "\nReceiver balance limit exceeded.\n";

            return;
        }


        // Execute transfer.

        if (!sender->withdraw(amount)) {

            cout << "\nTransfer failed.\n";

            return;
        }


        if (!receiver->deposit(amount)) {

            // Roll back the sender's balance.

            sender->deposit(amount);

            cout << "\nTransfer failed and was reversed.\n";

            return;
        }


        recordTransaction(
            "TRANSFER_OUT",
            senderNumber,
            amount,
            sender->getBalance(),
            "Transfer to " + receiverNumber
        );


        recordTransaction(
            "TRANSFER_IN",
            receiverNumber,
            amount,
            receiver->getBalance(),
            "Transfer from " + senderNumber
        );


        saveAccounts();


        cout << "\nTRANSFER SUCCESSFUL!\n";

        cout << "Sender Balance: KES "
             << sender->getBalance() << endl;

        cout << "Receiver Balance: KES "
             << receiver->getBalance() << endl;
    }


    // --------------------------------------------
    // CHECK ACCOUNT BALANCE
    // --------------------------------------------

    void checkBalance() {

        string number;

        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        account->display();
    }


    // --------------------------------------------
    // DISPLAY ALL CUSTOMERS
    // --------------------------------------------

    void displayCustomers() {

        if (customers.empty()) {

            cout << "\nNo customers registered.\n";

            return;
        }


        cout << "\n========== CUSTOMER LIST ==========\n";


        for (const auto& customer : customers) {

            customer.display();

            cout << "----------------------------------\n";
        }
    }


    // --------------------------------------------
    // DISPLAY ALL ACCOUNTS
    // --------------------------------------------

    void displayAccounts() {

        if (accounts.empty()) {

            cout << "\nNo accounts available.\n";

            return;
        }


        cout << "\n========== BANK ACCOUNTS ==========\n";


        for (const auto& account : accounts) {

            account.display();

            cout << "----------------------------------\n";
        }
    }


    // --------------------------------------------
    // SEARCH CUSTOMER
    // --------------------------------------------

    void searchCustomer() {

        string id;

        cout << "\nENTER CUSTOMER ID: ";

        cin >> id;


        Customer* customer = findCustomer(id);


        if (customer == nullptr) {

            cout << "\nCustomer not found.\n";

            return;
        }


        customer->display();
    }


    // --------------------------------------------
    // FREEZE ACCOUNT
    // --------------------------------------------

    void freezeAccount() {

        string number;

        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        if (account->isClosed()) {

            cout << "\nClosed accounts cannot be frozen.\n";

            return;
        }


        if (account->isFrozen()) {

            cout << "\nAccount is already frozen.\n";

            return;
        }


        account->freeze();

        saveAccounts();


        cout << "\nACCOUNT FROZEN SUCCESSFULLY.\n";
    }


    // --------------------------------------------
    // UNFREEZE ACCOUNT
    // --------------------------------------------

    void unfreezeAccount() {

        string number;

        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        if (account->isClosed()) {

            cout << "\nClosed accounts cannot be activated.\n";

            return;
        }


        if (!account->isFrozen()) {

            cout << "\nAccount is already active.\n";

            return;
        }


        account->unfreeze();

        saveAccounts();


        cout << "\nACCOUNT ACTIVATED SUCCESSFULLY.\n";
    }


    // --------------------------------------------
    // CLOSE ACCOUNT
    // --------------------------------------------

    void closeAccount() {

        string number;

        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        if (account->isClosed()) {

            cout << "\nAccount is already closed.\n";

            return;
        }


        if (account->getBalance() != 0) {

            cout << "\nAccount balance must be zero before closure.\n";

            return;
        }


        account->close();

        saveAccounts();


        cout << "\nACCOUNT CLOSED SUCCESSFULLY.\n";
    }


    // --------------------------------------------
    // TRANSACTION HISTORY
    // --------------------------------------------

    void transactionHistory() {

        string number;

        cout << "\nENTER ACCOUNT NUMBER: ";

        cin >> number;


        BankAccount* account = findAccount(number);


        if (account == nullptr) {

            cout << "\nAccount not found.\n";

            return;
        }


        cout << "\n========== TRANSACTION HISTORY ==========\n";

        cout << left
             << setw(15) << "ID"
             << setw(15) << "TYPE"
             << setw(15) << "ACCOUNT"
             << setw(12) << "AMOUNT"
             << setw(12) << "BALANCE"
             << "DATE" << endl;


        bool found = false;


        for (const auto& transaction : transactions) {

            if (transaction.getAccountNumber() == number) {

                transaction.display();

                found = true;
            }
        }


        if (!found) {

            cout << "\nNo transactions found.\n";
        }
    }


    // --------------------------------------------
    // BANK FINANCIAL SUMMARY
    // --------------------------------------------

    void bankSummary() {

        double totalDeposits = 0;

        int activeAccounts = 0;

        int frozenAccounts = 0;

        int closedAccounts = 0;


        for (const auto& account : accounts) {

            if (account.isClosed()) {

                closedAccounts++;
            }

            else if (account.isFrozen()) {

                frozenAccounts++;
            }

            else {

                activeAccounts++;
            }


            if (!account.isClosed()) {

                totalDeposits += account.getBalance();
            }
        }


        cout << "\n========== BANK SUMMARY ==========\n";

        cout << "Bank Name: "
             << bankName << endl;

        cout << "Total Customers: "
             << customers.size() << endl;

        cout << "Total Accounts: "
             << accounts.size() << endl;

        cout << "Active Accounts: "
             << activeAccounts << endl;

        cout << "Frozen Accounts: "
             << frozenAccounts << endl;

        cout << "Closed Accounts: "
             << closedAccounts << endl;

        cout << "Total Transactions: "
             << transactions.size() << endl;

        cout << "Total Account Balances: KES "
             << fixed << setprecision(2)
             << totalDeposits << endl;
    }


    // --------------------------------------------
    // SAVE CUSTOMERS
    // --------------------------------------------

    void saveCustomers() {

        ofstream file("customers.dat");

        if (!file) {

            cerr << "Unable to save customers.\n";

            return;
        }


        for (const auto& customer : customers) {

            file << customer.serialize() << '\n';
        }
    }


    // --------------------------------------------
    // SAVE ACCOUNTS
    // --------------------------------------------

    void saveAccounts() {

        ofstream file("accounts.dat");

        if (!file) {

            cerr << "Unable to save accounts.\n";

            return;
        }


        for (const auto& account : accounts) {

            file << account.serialize() << '\n';
        }
    }


    // --------------------------------------------
    // SAVE TRANSACTIONS
    // --------------------------------------------

    void saveTransactions() {

        ofstream file("transactions.dat");

        if (!file) {

            cerr << "Unable to save transactions.\n";

            return;
        }


        for (const auto& transaction : transactions) {

            file << transaction.serialize() << '\n';
        }
    }


    // --------------------------------------------
    // LOAD ALL BANK DATA
    // --------------------------------------------

    void loadData() {

        string line;


        // LOAD CUSTOMERS

        ifstream customerFile("customers.dat");


        while (getline(customerFile, line)) {

            if (line.empty()) {
                continue;
            }

            Customer customer =
                Customer::deserialize(line);

            customers.push_back(customer);


            string id = customer.getID();

            try {

                int number = stoi(id.substr(3));

                nextCustomerID =
                    max(nextCustomerID, number + 1);
            }

            catch (...) {
                cerr << "Invalid customer ID encountered.\n";
            }
        }


        // LOAD ACCOUNTS

        ifstream accountFile("accounts.dat");


        while (getline(accountFile, line)) {

            if (line.empty()) {
                continue;
            }

            BankAccount account =
                BankAccount::deserialize(line);

            accounts.push_back(account);


            string id = account.getAccountNumber();

            try {

                int number = stoi(id.substr(3));

                nextAccountID =
                    max(nextAccountID, number + 1);
            }

            catch (...) {
                cerr << "Invalid account number encountered.\n";
            }
        }


        // LOAD TRANSACTIONS

        ifstream transactionFile("transactions.dat");


        while (getline(transactionFile, line)) {

            if (line.empty()) {
                continue;
            }

            Transaction transaction =
                Transaction::deserialize(line);

            transactions.push_back(transaction);


            string id = transaction.getID();

            try {

                int number = stoi(id.substr(3));

                nextTransactionID =
                    max(nextTransactionID, number + 1);
            }

            catch (...) {
                cerr << "Invalid transaction ID encountered.\n";
            }
        }

    }


    // --------------------------------------------
    // MAIN BANK MENU
    // --------------------------------------------

    void displayMenu() {

        int choice = 0;


        do {

            cout << "\n\n";

            cout << "========================================\n";

            cout << "       " << bankName << "\n";

            cout << "       BANK OPERATING SYSTEM\n";

            cout << "========================================\n";


            cout << "1.  Register Customer\n";

            cout << "2.  Create Bank Account\n";

            cout << "3.  Deposit Money\n";

            cout << "4.  Withdraw Money\n";

            cout << "5.  Transfer Money\n";

            cout << "6.  Check Account Balance\n";

            cout << "7.  Display All Customers\n";

            cout << "8.  Display All Accounts\n";

            cout << "9.  Search Customer\n";

            cout << "10. Freeze Account\n";

            cout << "11. Unfreeze Account\n";

            cout << "12. Close Account\n";

            cout << "13. Transaction History\n";

            cout << "14. Bank Financial Summary\n";

            cout << "15. Save Bank Data\n";

            cout << "0.  Exit System\n";


            cout << "========================================\n";

            cout << "Enter Choice: ";


            if (!(cin >> choice)) {

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                cout << "\nInvalid input. Enter a number.\n";

                continue;
            }


            switch (choice) {

                case 1:
                    registerCustomer();
                    break;


                case 2:
                    createAccount();
                    break;


                case 3:
                    depositMoney();
                    break;


                case 4:
                    withdrawMoney();
                    break;


                case 5:
                    transferMoney();
                    break;


                case 6:
                    checkBalance();
                    break;


                case 7:
                    displayCustomers();
                    break;


                case 8:
                    displayAccounts();
                    break;


                case 9:
                    searchCustomer();
                    break;


                case 10:
                    freezeAccount();
                    break;


                case 11:
                    unfreezeAccount();
                    break;


                case 12:
                    closeAccount();
                    break;


                case 13:
                    transactionHistory();
                    break;


                case 14:
                    bankSummary();
                    break;


                case 15:

                    saveCustomers();

                    saveAccounts();

                    saveTransactions();

                    cout << "\nBANK DATA SAVED.\n";

                    break;


                case 0:

                    saveCustomers();

                    saveAccounts();

                    saveTransactions();

                    cout << "\nBANK SYSTEM SHUTTING DOWN...\n";

                    cout << "All data saved.\n";

                    break;


                default:

                    cout << "\nInvalid menu selection.\n";

            }


        } while (choice != 0);

    }

};


// ================================================
// 5. MAIN FUNCTION
// ================================================

int main() {

    cout << fixed << setprecision(2);


    cout << "\n";

    cout << "========================================\n";

    cout << "       WELCOME TO BOS\n";

    cout << "       BANK OPERATING SYSTEM\n";

    cout << "========================================\n";


    Bank bank("BOS NATIONAL BANK");


    bank.displayMenu();


    return 0;
}
