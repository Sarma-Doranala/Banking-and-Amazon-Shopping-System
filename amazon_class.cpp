#include<iostream>
#include "bank_class.h"
using namespace std;

amazon :: amazon()
{
    cout<<"in the amazon constrctor"<<endl;
    cout<<"Enter the number of products : ";
    cin>>n;
    if(n<0) { cout<<"invalid size"<<endl; n=0; }
    ptr=new product[n];
    for(int i=0;i<n;i++)
    {
        cout<<endl<<"ENTER "<<i<<" products details"<<endl;
        cout<<"Enter the product name : ";
        cin>>ws;
        cin.getline(ptr[i].product_name,100);
        cout<<"Enter the cost of the product : ";
        cin>>ptr[i].product_cost;
        cout<<"Enter the product quantity : ";
        cin>>ptr[i].product_quantity;
        cout<<"Enter the product ID : ";
        cin>>ptr[i].product_id;
    }
    cart_count=0;
    total_cost=0;
}
amazon :: ~amazon() { delete[] ptr; }
void amazon :: display_product_name()
{
    if(n<=0) { cout<<"NO PRODUCTS AVALIABLE"<<endl; return; }
    else for(int i=0;i<n;i++) cout<<"PRODUCT name : "<<ptr[i].product_name<<" (index"<<i<<")"<<endl;
}
void amazon :: particular_product_details(int x)
{
    if(x<0||x>=n) { cout<<"INVALID product details"<<endl; return; }
    cout<<"Product name : "<<ptr[x].product_name<<endl;
    cout<<"Product cost : "<<ptr[x].product_cost<<endl;
    cout<<"Product quantity : "<<ptr[x].product_quantity<<endl;
    cout<<"Product id : "<<ptr[x].product_id<<endl;
}
void amazon :: add_cart()
{
    if(n<=0) { cout<<"no products avaliable"<<endl; return; }
    display_product_name();
    cout<<endl<<"Select the product from above list"<<endl;
    int select;
    cin>>select;
    if(select<0||select>=n) { cout<<"INVALID product number"<<endl; return; }
    cout<<endl;
    particular_product_details(select);
    cout<<endl;
    int num;
    cout<<"Enter the quantity you want to select : ";
    cin>>num;
    if(num<=0||num>ptr[select].product_quantity) { cout<<"Invaild quantity selected"<<endl; return; }
    int pos = -1;
    for(int i=0;i<cart_count;i++) if(cart[i]==&ptr[select]) { pos=i; break; }
    if(pos==-1)
    {
        if(cart_count>=100) { cout<<"Cart if full"<<endl; return; }
        pos = cart_count;
        cart[pos]=&ptr[select];
        cart_qty[pos] = 0;
        cart_count++;
    }
    cart_qty[pos]+=num;
    ptr[select].product_quantity -= num;
    total_cost += ptr[select].product_cost*num;
    cout<<"Added to cart"<<endl;
}
void amazon :: view_cart()
{
    if(cart_count==0) { cout<<"Cart is empty"<<endl; return; }
    cout<<endl<<"YOUR CART DETAILS"<<endl;
    for(int i=0;i<cart_count;i++)
    {
         cout<<endl<<"Cart item number : "<<i<<endl;
         cout<<"Product name : "<<cart[i]->product_name<<endl;
         cout<<"Product cost : "<<cart[i]->product_cost<<endl;
         cout<<"Quantity in cart : "<<cart_qty[i]<<endl;
         cout<<"Product id : "<<cart[i]->product_id<<endl;
         cout<<"Item total : "<<cart[i]->product_cost*cart_qty[i]<<endl;
    }
    cout<<endl<<"Total cost : "<<total_cost<<endl;
}
void amazon :: remove_cart()
{
    if(cart_count==0) { cout<<"cart is empty"<<endl; return; }
    view_cart();
    int idx;
    cout<<"enter the cart item number to remove : ";
    cin>>idx;
    if(idx<0||idx >= cart_count) { cout<<"invalid cart item number"<<endl; return; }
    cart[idx]->product_quantity += cart_qty[idx];
    total_cost -= cart[idx]->product_cost*cart_qty[idx];
    for(int i=idx;i<cart_count-1;i++) { cart[i]=cart[i+1]; cart_qty[i]=cart_qty[i+1]; }
    cart_count--;
    if(cart_count==0) total_cost=0;
    cout<<"Item removed from the cart"<<endl;
}
void amazon :: payment(PNB_bank &b, HDFC_bank &h)
{
    cout<<endl<<"**** PAYMENT *****"<<endl;
    if(cart_count==0) { cout<<"Cart is empty and nothing to pay"<<endl; return; }
    view_cart();
    cout<<endl<<"Make payment total amount : "<<total_cost<<endl;
    int attempts=3;
    int verified =0;
    while(attempts > 0)
    {
        if(b.verify_password()==1) { verified = 1; break; }
        attempts--;
        cout<<"Invalid password"<<endl;
        cout<<"Remaining attempts : "<<attempts<<endl;
    }
    if(verified==0) { cout<<"Maximum attempts reached and payment has been canceled"<<endl; return; }
    if(b.balance < total_cost)
    {
        cout<<"Insufficient balance"<<endl;
        cout<<"PNB balance : "<<b.balance<<"  Total cost : "<<total_cost<<endl;
        cout<<"You are short by : "<<total_cost - b.balance<<endl;
        cout<<"you want to transfer fund from HDFC bank ?"<<endl;
        char ch;
        cout<<"select y : if want to transfer or n : no need to transfer : ";
        cin>>ch;
        cin.ignore(1000, '\\n');
        if(ch=='n' ||ch == 'N') { cout<<"fund transfer has been canceled"<<endl; cout<<"Thankyou"<<endl; return; }
        else if(ch=='y'||ch=='Y')
        {
            cout<<"fund transfer has been selected"<<endl;
            h.fund_transfer(b);
            if(b.balance < total_cost) { cout<<"Balance is still not enough, payment has been canceled"<<endl; return; }
        }
        else { cout<<"invalid option, payment has been canceled"<<endl; return; }
    }
    b.balance -= total_cost;
    cout<<"PAYMENT SUCCESSFUL, paid "<<total_cost<<endl;
    b.balance_enquiry();
    cart_count=0;
    total_cost=0;
}
