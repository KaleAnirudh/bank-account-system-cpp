#include <bits/stdc++.h>

using namespace std;

class Account 
{
    private:
    string type, name;
    long long acc_num;
    long long balance;

    public:
    
    void check_bal()
    {   
        cout<<endl;
        cout<<"Account number: "<<acc_num<<endl;
        cout<<"Balance : "<<balance<<" Rs"<<endl;
    }

    void deposit (long long amt)
    {
        if(amt > 0)
        {
            balance += amt;
            cout<<endl;
            cout<<"Amount deposited successfully!"<<endl;
            check_bal();
        }
        else
        {
            cout<<endl;
            cout<<"Invalid Amount to deposite"<<endl;
            check_bal();
        }
    }

    void withdraw (long long amt)
    {
        if(amt <= balance && amt > 0)
        {
            balance -= amt;
            cout<<endl;
            cout<<"Amount withdrawn successfully!"<<endl;
            check_bal();
        }
        else
        {
            cout<<endl;
            cout<<"Invalid Amount to withdraw"<<endl;
            check_bal();
        }
    }

    Account(string t, string n, long long num, long long bal)
    {
        type = t;
        name = n;
        acc_num = num;
        balance = bal;
    }
};

int main()
{
    Account a("saving", "Anirudh Kale", 952545265789, 10000);
    a.check_bal();
    a.deposit(100);
    a.withdraw(1500);
    return 0;
}