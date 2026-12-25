#include<iostream>

// Interfaces | Abstract Classes - Pure Virtaul functions
/*
* Think of a store and they have a Payment system. they offer you a choice of to pay in Cash, Paypal and Credit Card. and you can choose one of them to pay. However, each payment
* -option should have their own rules, implementations that how they are gonna handle the payment which is different when its Paypal and when its Cash. 
* In here, the main feature that the store going to give us is to pay. to not work for them or clean. just pay. this is the main feature and this features also have options. 
* The pure virtual function is the pay() itself, the feature itself. pure virtaul function will be in base class and it tells other inherited classes that "hey man, I dont care
* -if you are okay with this or not, but if you want to use the feature pay(), you need to implement it yourself. if its cash, put a casheir to collect it or if its Credit, have
* a POS.". This way, everyone would have their own implementations and non mismatch at all. suppose we have an object Payment pay; pay.pay(); how the payment gonna be proceessed?
* It cannot, becuase a payment is a feature, not an implementation. COMPILER ERROR. we can do CreditCard::pay(), but we cannot do Payment::pay(). its ambigous. 
* This is the reason we use pure virtaul functions by making the base class func = 0. ZERO DOES NOT MEAN ITS 0. IT MEANS ITS PURE. JUST A SIGN. 
*.
*.
* SIMPLY. 
* making it pure virtaul means like something like "hey we have such a feature like pay(), you can pay any way" but it does not tell you just pay I will handle, 
* -the team behind should have their own disks for each payment, if its bank transfer, they should show IBAN, if credit card, the POS... so the pay() in BASE class 
* -will act like a feature instead of a real implementation. and we cannot call the feature itself, but we can be aware that such a feature exist.
*/


class Payment {
    public:
        virtual void pay() = 0;
        virtual ~Payment() = default;
};

class CreditCard : public Payment{
    public:
        void pay() override {
            std::cout << "POS is ready! pay with your credit card\n";
        }
};

class Cash : public Payment{
    public:
        void pay() override{
            std::cout <<"Hey, I am John, wanna pay in cash? I can help\n";
        }
};

class Paypal : public Payment{
    public:
        void pay() override{
            std::cout << "Authorization being set. pay in a minute\n";
        }
};

int main(){
    // Payment p;  // ERROR : object of abstract class type Payment is not allowed. // coz its just a feature dude. you just can know feature exist. but cannot call
    Payment* p = new CreditCard;    // OK. 
    p->pay();                      //  POS is ready! pay with your credit card
    Cash c1; c1.pay();            //   OK. 
    delete p;
    return 0;
}