#include<iostream>
#include<cstring>
#include "bank_class.h"
using namespace std;

PNB_bank :: PNB_bank()
{
    cout << endl << "**** IN CONSTRUCTOR ****" << endl;
    balance = 1000.00;
    cout << "enter the account number : ";
    cin >> accno;
    cin.ignore(1000, '\\n');
    cout << "enter the name : ";
    cin.getline(name,100);
    cout << "enter the pin : ";
    cin.getline(pin,50);
}
void PNB_bank :: set_password()
{
    cout << endl << "**** SET PASSWORD ****" << endl;
    cout << "enter the password : ";
    cin.getline(pin,50);
    cout << "password set successfully" << endl;
}
int PNB_bank :: verify_password()
{
    cout << endl << "**** VERIFY PASSWORD ****" << endl;
    char key[50];
    cout << "enter the password : ";
    cin.getline(key,50);
    if(strcmp(key,pin)==0) return 1;
    else return 0;
}
void PNB_bank :: change_password()
{
    cout << endl << "**** CHANGE PASSWORD ****" << endl;
    char old[50];
    char new_one[50];
    cout << "enter the old password : ";
    cin.getline(old,50);
    if(strcmp(old,pin)!=0) cout << "**** INVALID PASSWORD ****" << endl;
    else
    {
        cout << "enter the new password : ";
        cin.getline(new_one,50);
        strcpy(pin,new_one);
        cout << "password changed successfully" << endl;
    }
}
void PNB_bank :: deposit()
{
    cout<<endl<<"**** DEPOSIT FUNCTION ****"<<endl;
    float amount;
    int count=3;
    int key;
    while(count > 0)
    {
        key=verify_password();
        if(key==1) { cout<<"CORRECT PASSWORD"<<endl; break; }
        else { count--; cout<<"Invalid Password"<<endl; cout<<"Remaining attempts : "<<count<<endl; }
    }
    if(count==0)
    {
        cout<<"MAXIMUM ATTEMPTS REACHED"<<endl;
        forget_password();
        cout<<"Please enter the new pasword"<<endl;
        if(verify_password()==0) { cout<<"invalid password deposit canceled"<<endl; return; }
    }
    cout<<"enter the amount to be deposited : ";
    cin>>amount;
    if(amount<=0) { cout<<"invalid amount"<<endl; return; }
    balance+=amount;
    balance_enquiry();
}
void PNB_bank :: withdraw()
{
    cout << endl << "**** WITHDRAW FUNCTION ****" << endl;
    float amount;
    int key = verify_password();
    if(key == 1)
    {
        cout << "correct password" << endl;
        cout << "enter the amount to withdraw : ";
        cin >> amount;
        if(amount <= 0) cout << "**** INVALID AMOUNT ****" << endl;
        else if(amount > balance) cout << "**** INSUFFICIENT BALANCE ****" << endl;
        else { balance -= amount; cout << "CURRENT BALANCE : " << balance << endl; }
    }
    else cout << "**** INVALID PASSWORD ****" << endl;
}
void PNB_bank :: forget_password()
{
    cout<<endl<<"**** FORGOT PASSWORD ****"<<endl;
    char key1[50];
    char key2[50];
    cin.ignore(1000, '\\n');
    cout<<"enter the new password : ";
    cin.getline(key1,50);
    cin.ignore();
    cout<<"RE-ENTER the new password : ";
    cin.getline(key2,50);
    cin.ignore();
    if(strcmp(key1,key2)==0) { pin[0] = '\\0'; strcpy(pin,key1); cout<<"**** password changed successfully ****"<<endl; }
    else cout<<"miss-match of new password and re enter new password"<<endl;
}
void PNB_bank :: balance_enquiry()
{
    cout<<endl<<"**** BALANCE ENQUIRY ****"<<endl;
    cout<<"the current balance : "<<balance<<endl;
}
HDFC_bank :: HDFC_bank()
{
    cout << endl << "**** IN HDFC CONSTRUCTOR ****" << endl;
    amount = 5000;
}
void HDFC_bank :: fund_transfer(PNB_bank &b)
{
    cout << endl << "**** FUND TRANSFER (HDFC to PNB) ****" << endl;
    int attempts = 3;
    int verified = 0;
    while(attempts > 0)
    {
        if(b.verify_password() == 1) { verified = 1; break; }
        attempts--;
        cout << "Invalid password" << endl;
        cout << "Remaining attempts : " << attempts << endl;
    }
    if(verified == 0) { cout << "Maximum attempts reached and fund transfer has been canceled" << endl; return; }
    cout << "HDFC balance : " << amount << endl;
    float x;
    cout << "enter the amount to transfer : ";
    cin >> x;
    if(x <= 0) { cout << "**** INVALID AMOUNT ****" << endl; return; }
    if(x > amount) { cout << "**** INSUFFICIENT HDFC BALANCE ****" << endl; return; }
    amount -= x;
    b.balance += x;
    cout << "transfer successful" << endl;
    cout << "HDFC balance : " << amount << endl;
    cout << "PNB balance : " << b.balance << endl;
}
