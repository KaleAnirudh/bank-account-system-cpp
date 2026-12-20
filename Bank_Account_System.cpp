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
    cout<<"Enter the name of account holder: ";
    getline(cin, name);
    cout<<"Enter account type: ";
    cin>>type;
    long long in_amt, acc_num;
    in_amt = get_amount("Enter starting deposit to create your account: ");
    acc_num = bank.createAcc(type, name, in_amt);
    cout<<"Your account is created!"<<endl;
    cout<<"your created account number: "<<acc_num<<endl;

    long long num = get_acc_num("Enter account number: ");
    long long amt = get_amount("Enter amount to deposit: ");
    if(bank.deposit(num, amt))
        cout<<"Amount deposited successfully!"<<endl;
    else
        cout<<"Account not found or Invalid amount"<<endl;

    num = get_acc_num("Enter account number: ");
    amt = get_amount("Enter amount to withdraw: ");
    if(bank.withdraw(num, amt))
        cout<<"Amount withdrawn successfully!"<<endl;
    else
        cout<<"Account not found, Insufficient Balance or Invalid amount"<<endl;

    num = get_acc_num("Enter account number: ");
    if(!(bank.showBalance(num)))
        cout<<"Account not found"<<endl;
    
    num = get_acc_num("Enter account number: ");
    if(!(bank.showHistory(num)))
        cout<<"Account not found"<<endl;
    return 0;
}
