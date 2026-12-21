#include <iostream>
#include <string>
#include <vector>
#include <random>

using namespace std;



class Transaction
{
    private:
    
    string type;
    long long amount;
    long long balance_after;
    
    
    public:

    Transaction(string t, long long amt, long long ba)
    {
        type = t;
        amount = amt;
        balance_after = ba;
    }

    void print() const
    {
        cout<<"Type: "<<type<<" | "<<"Amount: Rs."<<amount<<" | Balance-After: Rs."<<balance_after<<endl;
    }

};



class Account 
{
    private:
    string type, name;
    long long acc_num;
    long long balance;

    vector<Transaction> history;

    public:
    
    void check_bal()
    {   
        cout<<endl;
        cout<<"Account Holder Name: "<<name<<endl;
        cout<<"Account Number: "<<acc_num<<endl;
        cout<<"Balance : "<<balance<<" Rs"<<endl;
    }

    bool deposit (long long amt)
    {
        if(amt > 0)
        {
            balance += amt;
            Transaction t("Deposit", amt, balance);
            history.push_back(t);
            return true;
        }
        else
            return false;
    }

    bool withdraw (long long amt)
    {
        if(amt <= balance && amt > 0)
        {
            balance -= amt;
            Transaction t("Withdraw", amt, balance);
            history.push_back(t);
            return true;
        }
        else
            return false;
    }

    void ShowHistory()
    {
        cout<<"Account Holder Name: "<<name<<endl;
        cout<<"Account Number: "<<acc_num<<endl;
        for(const auto& t : history)
        {
            t.print();
        }
    }

    long long getAccNum()const
    {
        return acc_num;
    }

    Account(string t, string n, long long num, long long bal)
    {
        type = t;
        name = n;
        acc_num = num;
        balance = bal;
        Transaction T("Opening deposit", bal, bal);
        history.push_back(T);
    }
};



class Bank
{
    private:

    vector<Account> accounts;

    
    public:

    int findAccount(long long Acc_num) const
    {
        for(size_t i = 0; i < accounts.size(); i++)
        {   
            if(accounts[i].getAccNum() == Acc_num)
                return i;
        }
        return -1;
    }

    long long generateNumber()
    {
        static mt19937_64 gen(random_device{}());
        uniform_int_distribution<long long> dist(900000000000, 999999999999);
        return dist(gen);
    }

    long long createAcc(string type, string name, long long amount)
    {
        long long num = generateNumber();
        while(findAccount(num) != -1)
        {
            num = generateNumber();
        }
        accounts.push_back(Account(type, name, num, amount));
        return num;
    }

    bool deposit(long long acc_num, long long amt)
    {
        int index = findAccount(acc_num);
        if(index == -1)
            return false;
        return accounts[index].deposit(amt);
    }

    bool withdraw(long long acc_num, long long amt)
    {
        int index = findAccount(acc_num);
        if(index == -1)
            return false;
        return accounts[index].withdraw(amt);
    }

    bool showBalance(long long acc_num)
    {
        int index = findAccount(acc_num);
        if(index == -1)
            return false;
        accounts[index].check_bal();
        return true;
    }

    bool showHistory(long long acc_num)
    {
        int index = findAccount(acc_num);
        if(index == -1)
            return false;
        accounts[index].ShowHistory();
        return true;
    }

    bool transfer(long long acc_num1, long long acc_num2, long long amt)
    {
        if(findAccount(acc_num1) != -1 && findAccount(acc_num2) != -1)
        {
            if(acc_num1 == acc_num2)
                return false;
            if(withdraw(acc_num1, amt))
            {
                deposit(acc_num2, amt);
                return true;
            }
        }
        return false;
    }
};



long long get_amount(string prompt)
{
    long long amt;
    cout<<prompt;
    cin>>amt;
    while(cin.fail() || amt <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout<<"Invalid amount, try again!"<<endl<<"Amount: ";
        cin>>amt;
    }
    cin.ignore(1000, '\n');
    return amt;
}

long long get_acc_num(string prompt)
{
    long long num;
    cout<<prompt;
    cin>>num;
    while(cin.fail() || !(num >= 900000000000 && num <= 999999999999))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout<<"Invalid account number, try again!"<<endl<<"Account number: ";
        cin>>num;
    }
    cin.ignore(1000, '\n');
    return num;
}



int main()
{
    Bank bank;
    string name, type;
    cout<<"For Account 1: "<<endl;
    cout<<"Enter account holder name: ";
    getline(cin, name);
    cout<<"Enter account type: ";
    cin>>type;
    long long acc_num1, acc_num2, in_amt1, in_amt2, amt;
    in_amt1 = get_amount("Enter inital ammount to create your account: ");
    acc_num1 = bank.createAcc(type, name, in_amt1);

    cout<<endl<<"For Account 2: "<<endl;
    cout<<"Enter account holder name: ";
    getline(cin, name);
    cout<<"Enter account type: ";
    cin>>type;
    in_amt2 = get_amount("Enter inital deposite to create account: ");
    acc_num2 = bank.createAcc(type, name, in_amt2);

    amt = get_amount("Enter amount to transfer: ");
    if(bank.transfer(acc_num1, acc_num2, amt))
    {
        cout<<"Amount Transfered successfully!"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);   
    }
    else
    {
        cout<<"Insuffiecient balance or invalid amount or invalid account number"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);
    }

    amt = get_amount("Enter amount to transfer: ");
    if(bank.transfer(acc_num1, acc_num2, amt))
    {
        cout<<"Amount Transfered successfully!"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);
    } 
    else    
    {
        cout<<"Insufficient balance or invalid amount or invalid account number"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);
    }

    amt = get_amount("Enter amount to transfer: ");
    if(bank.transfer(acc_num1, acc_num2, amt))
    {
        cout<<"Amount Transfered successfully!"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);   
    }
    else
    {
        cout<<"Insuffiecient balance or invalid amount or invalid account number"<<endl;
        bank.showBalance(acc_num1);
        bank.showBalance(acc_num2);
    }

    amt = get_amount("Enter amount to transfer: ");
    if(bank.transfer(acc_num1, acc_num1, amt))
    {
        cout<<"Amount Transfered successfully!"<<endl;
        bank.showBalance(acc_num1);
    }
    else
    {
        cout<<"Insuffiecient balance or invalid amount or invalid account number"<<endl;
        bank.showBalance(acc_num1);
    }

    amt = get_amount("Enter amount to transfer: ");
    if(bank.transfer(acc_num1, 987456321000, amt))
    {
        cout<<"Amount Transfered successfully!"<<endl;
        bank.showBalance(acc_num1);
    }
    else
    {
        cout<<"Insuffiecient balance or invalid amount or invalid account number"<<endl;
        bank.showBalance(acc_num1);
    }
    
    return 0;
}
