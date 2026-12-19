#include <iostream>
#include <string>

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
        cout<<"Account Holder Name: "<<name<<endl;
        cout<<"Account Number: "<<acc_num<<endl;
        cout<<"Balance : "<<balance<<" Rs"<<endl;
    }

    bool deposit (long long amt)
    {
        if(amt > 0)
        {
            balance += amt;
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
            return true;
        }
        else
            return false;
    }

    Account(string t, string n, long long num, long long bal)
    {
        type = t;
        name = n;
        acc_num = num;
        balance = bal;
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

int main()
{
    Account a("saving", "Anirudh Kale", 952545265789, 10000);
    string type, name;
    long long acc_num, St_amount;
    cout<<"Name of account holder: ";
    getline(cin, name);
    cout<<"Type of Account: ";
    cin>>type;
    cout<<"Account number: ";
    cin>>acc_num;   //temporary: Bank will generate this later.
    St_amount = get_amount("Starting deposit: ");
    Account b(type, name, acc_num, St_amount);
    b.check_bal();
    if(b.deposit(1500))
        cout<<"Amount is deposited successfully!"<<endl;
    else
        cout<<"Invalid amount to deposit!"<<endl;
    if(b.withdraw(1000))
        cout<<"Amount withdrawn successfully!"<<endl;
    else
        cout<<"Insuffiecient balance or Invalid amount!"<<endl;
    if(b.deposit(-10000))
        cout<<"Amount is deposited successfully!"<<endl;
    else
        cout<<"Invalid amount to deposit!"<<endl;
    if(b.withdraw(2000))
        cout<<"Amount withdrawn successfully!"<<endl;
    else
        cout<<"Insuffiecient balance or Invalid amount!"<<endl;
    if(b.withdraw(1500))
        cout<<"Amount withdrawn successfully!"<<endl;
    else
        cout<<"Insuffiecient balance or Invalid amount!"<<endl;
    a.check_bal();
    if(a.deposit(100))
        cout<<"Amount deposited successfully!"<<endl;
    else
        cout<<"Invalid amount to deposit!"<<endl;
    if(a.withdraw(1500))
        cout<<"Amount withdrawn successfully!"<<endl;
    else
        cout<<"Insuffiecient balance or Invalid amount!"<<endl;
    return 0;
}
