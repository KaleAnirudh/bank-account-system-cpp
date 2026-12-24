#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <fstream>
#include <cctype>
#include <exception>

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

    void saveFile(ofstream& out) const
    {
        out<<type<<"|"<<amount<<"|"<<balance_after<<endl;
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

    void saveFile(ofstream& out) const
    {
        out<<"===ACCOUNT==="<<endl;
        out<<"Name: "<<name<<endl;
        out<<"Type: "<<type<<endl;
        out<<"Number: "<<acc_num<<endl;
        out<<"Balance: "<<balance<<endl;
        out<<"History:"<<endl;
        for(const auto& t : history)
        {
            t.saveFile(out);
        }
    }

    void AddRecord(string type, long long amt, long long after_balance)
    {
        Transaction t(type, amt, after_balance);
        history.push_back(t);
    }

    Account(string t, string n, long long num, long long bal, bool fromfile)
    {
        type = t;
        name = n;
        acc_num = num;
        balance = bal;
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

    void saveFile()
    {
        ofstream out("bank.txt");
        for(const auto& t : accounts)
        {
            t.saveFile(out);
        }
        out.close();
    }

    void loadFile()
    {
        ifstream in("bank.txt");
        if(!in)
            return;
        string line, name, type;
        long long number = 0, balance = 0;
        while(getline(in, line))
        {
            if(line.empty())
                continue;

            try
            {
                if(line.substr(0, 6) == "Name: ")
                    name = line.substr(6);
                else if(line.substr(0, 6) == "Type: ")
                    type = line.substr(6);
                else if(line.substr(0, 8) == "Number: ")
                    number = stoll(line.substr(8));
                else if(line.substr(0, 9) == "Balance: ")
                    balance = stoll(line.substr(9));
                else if(line.substr(0, 8) == "History:")
                {
                    accounts.push_back(Account(type, name, number, balance, true));
                }
                else if(line == "===ACCOUNT===")
                {

                }
                else
                {
                    size_t p1 = line.find('|');
                    if(p1 == string::npos)
                        continue;
                    size_t p2 = line.find('|', p1 + 1);
                    if(p2 == string::npos)
                        continue;
                    if(accounts.empty())
                        continue;

                    string rtype = line.substr(0, p1);
                    long long amt = stoll(line.substr(p1 + 1, p2 - p1 - 1));
                    long long bal = stoll(line.substr(p2 + 1));
                    accounts.back().AddRecord(rtype, amt, bal);
                }
            }
            catch(const exception&)
            {

            }
        }
        in.close();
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

bool valid_name(const string& s)
{
    for(char c : s)
    {
        if(!isalpha((unsigned char)c) && c != ' ')
        {
            return false;
        }
    }
    if(s.find_first_not_of(' ') == string :: npos)
        return false;
    return true;
}



int main()
{
    Bank bank;
    bank.loadFile();
    cout<<"----------- ABC BANK -----------\n";
    cout<<"\nHow can we help you?\n";

    bool running = true;
    while(running)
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
                cin.ignore(1000, '\n');
                while(true)
                {
                    cout<<"Enter name of Account Holder: ";
                    getline(cin, name);
                    if(valid_name(name))
                        break;
                    cout<<"Name must contain only letters and spaces\n";
                }
                while(true)
                {
                    cout<<"Choose type of your account: \n";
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
            running = false;
            break;
            
        default:
            cout<<"Invalid choice chosen, try again!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            break;
        }
    }

    bank.saveFile();
    return 0;
}
