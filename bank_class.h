#ifndef BANK_CLASS_H
#define BANK_CLASS_H
class PNB_bank; //forward declaration
class HDFC_bank
{
    float amount;
    public :
            HDFC_bank();
            void fund_transfer(PNB_bank &b);
};

class PNB_bank
{
    private :
            int accno;
            char name[100];
            float balance;
            char pin[50];

    public :
            friend class amazon;
            friend class HDFC_bank;
            PNB_bank();
            void deposit();
            void withdraw();
            void forget_password();
            void balance_enquiry();
            void set_password();
            int verify_password();
            void change_password();
};

class amazon
{
    struct product
    {
        char product_name[100];
        float product_cost;
        int product_quantity;
        int product_id;
    };
    int n;
    product *ptr;
    product *cart[100];
    int cart_qty[100];
    int cart_count;
    float total_cost;
    public :
            amazon();
            ~amazon();
            void display_product_name();
            void particular_product_details(int x);
            void add_cart();
            void view_cart();
            void remove_cart();
            void payment(PNB_bank &b,HDFC_bank &h);
};

#endif
