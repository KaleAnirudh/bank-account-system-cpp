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
    string name, type;
    cout<<"Enter the name of account holder: ";
    getline(cin, name);
    cout<<"Enter account type: ";
    cin>>type;
    long long acc_num, in_amt;
    acc_num = get_acc_num("Enter account number to create your account: "); //temp account number for now, further bank will generate it
    in_amt = get_amount("Enter starting deposit to create your account: ");
    cout<<"Your account is created!"<<endl;

    Account b(type, name, acc_num, in_amt);
    b.check_bal();

    long long dept_amount;
    dept_amount = get_amount("Enter the amount to deposit: ");
    if (b.deposit(dept_amount))
        cout<<"Amount deposited successfully!"<<endl;
    else
        cout<<"Invalid amount to deposit"<<endl;
    b.check_bal();

    long long wth_amount = get_amount("Enter the amount to withdraw: ");
    if (b.withdraw(wth_amount))
        cout<<"Amount withdrawn successfully!"<<endl;
    else 
        cout<<"Insufficient balance or Invalid amount"<<endl;
    b.check_bal();

    b.ShowHistory();

    return 0;
}
