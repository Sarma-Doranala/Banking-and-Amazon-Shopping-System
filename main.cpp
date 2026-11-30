#include<iostream>
#include "bank_class.h"
using namespace std;

int main()
{
    PNB_bank obj;
    HDFC_bank hdfc;
    amazon shop;
    char choice;
    while(1)
    {
        cout<<endl<<"BANK : s.set_password v.verify_password c.change_password d.deposit w.withdraw f.forget_password b.balance enquiry"<<endl;
        cout<<"SHOP : a.add_to_cart m.my_cart r.remove_from_cart p.payment"<<endl;
        cout<<"e.exit"<<endl;
        cout<<"enter the choice : ";
        cin>>choice;
        cin.ignore();
        switch(choice)
        {
            case 's': case 'S': obj.set_password(); break;
            case 'v': case 'V':
                if(obj.verify_password()==1) cout<<"correct password"<<endl;
                else cout<<"wrong password"<<endl;
                break;
            case 'c': case 'C': obj.change_password(); break;
            case 'd': case 'D': obj.deposit(); break;
            case 'w': case 'W': obj.withdraw(); break;
            case 'f': case 'F': obj.forget_password(); break;
            case 'b': case 'B': obj.balance_enquiry(); break;
            case 'a': case 'A': shop.add_cart(); break;
            case 'm': case 'M': shop.view_cart(); break;
            case 'r': case 'R': shop.remove_cart(); break;
            case 'p': case 'P': shop.payment(obj,hdfc); break;
            case 'e': case 'E': return 0;
            default: cout<<"invalid option"<<endl;
        }
    }
    return 0;
}
