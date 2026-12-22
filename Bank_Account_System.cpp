#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <cstdlib>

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
    cout<<"----------- ABC BANK -----------\n";
    cout<<"\nHow can we help you?\n";

    while(true)
    {
        cout<<"1. Create a New Account\n";
        cout<<"2. Deposit Money\n";
        cout<<"3. Withdraw Money\n";
        cout<<"4. Transfer Money\n";
        cout<<"5. Show balance in your account\n";
        cout<<"6. Statement of your account\n";
        cout<<"7. Exit from Bank\n";
        int choice;
        cout<<"\nEnter your Choice: ";
        cin>>choice;
        switch (choice)
        {
        case 1:
            {
                string name, type;
                long long acc_num, in_amt;
                cout<<"Enter name of account holder: ";
                cin.ignore(1000, '\n');
                getline(cin, name);
                while(true)
                {
                    cout<<"Choose type of your account: ";
                    cout<<"1. Saving\n2. Current\n";
                    int c;
                    cin>>c;
                    if(c == 1)
                    {
                        type = "Saving";
                        break;
                    }
                    else if(c == 2)
                    {
                        type = "Current";
                        break;
                    }
                    else    
                    {
                        cout<<"Invalid type chosen, try again!\n";
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                }
                in_amt = get_amount("Enter initial deposit to create your account\n");
                acc_num = bank.createAcc(type, name, in_amt);
                cout<<"Your Account is created!\n";
                cout<<"Your Account Number is: "<<acc_num<<endl;
            }  
            break;
        
        case 2: 
            {
                long long acc_num, amt;
                acc_num = get_acc_num("Enter your Account number to deposit money: ");
                if(bank.findAccount(acc_num) == -1)
                {
                    cout<<"Invalid Account number!\n";
                    break;
                }
                amt = get_amount("Enter amount to deposit: ");
                if(bank.deposit(acc_num, amt))
                {
                    cout<<"Amount is deposited successfully!\n";
                    bank.showBalance(acc_num);
                }
            }
            break;

        case 3:
            {
                long long acc_num, amt;
                acc_num = get_acc_num("Enter your Account number to withdraw money: ");
                if(bank.findAccount(acc_num) == -1)
                {
                    cout<<"Invalid Account number!\n";
                    break;
                }
                amt = get_amount("Enter amount to withdraw: ");
                if(bank.withdraw(acc_num, amt))
                {
                    cout<<"Amount is withdrawn successfully!\n";
                    bank.showBalance(acc_num);
                }
                else
                {
                    cout<<"Insufficient balance\n";
                    bank.showBalance(acc_num);
                }
            }
            break;

        case 4:
            {
                long long acc_num1, acc_num2, amt;
                acc_num1 = get_acc_num("Enter the account number by which money should transfer: ");
                if(bank.findAccount(acc_num1) == -1)
                {
                    cout<<"Invalid Account number of sender!\n";
                    break;
                }
                acc_num2 = get_acc_num("Enter the account number to which money should transfer: ");
                if(bank.findAccount(acc_num2) == -1)
                {
                    cout<<"Invalid Account number of receiver!\n";
                    break;
                }
                if(acc_num1 == acc_num2)
                {
                    cout<<"Both account numbers are same!\n";
                    break;
                }
                amt = get_amount("Enter amount: ");
                if(bank.transfer(acc_num1, acc_num2, amt))
                {
                    cout<<"Amount is transferred successfully!\n";
                    bank.showBalance(acc_num1);
                    bank.showBalance(acc_num2);
                }
                else
                {
                    cout<<"Insufficient amount in sender's account\n";
                    bank.showBalance(acc_num1);
                    bank.showBalance(acc_num2);
                }
            }
            break;
        
        case 5:
            {
                long long acc_num;
                acc_num = get_acc_num("Enter account number to show balance: ");
                if(bank.findAccount(acc_num) == -1)
                {
                    cout<<"Invalid Account number!\n";
                    break;
                }
                bank.showBalance(acc_num);
            }
            break;
        
        case 6:
            {
                long long acc_num;
                acc_num = get_acc_num("Enter account number to show history: ");
                if(bank.findAccount(acc_num) == -1)
                {
                    cout<<"Invalid Account number!\n";
                    break;
                }
                bank.showHistory(acc_num);
            }
            break;

        case 7:
            exit(0);
            
        default:
            cout<<"Invalid choice chosen, try again!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            break;
        }
    }
    return 0;
}
