#include<iostream>
#include<stdexcept>
// Exception Hanlding. 
/*
* Exception handling is trying a code which can potentailly fail and throwing an error with that, and catching that expected error and continue to normal process of the program. 
* a try section tries a portion of code that may or may not can fail, if it not fails, it runs normally and executes instructions in order. if it fails, it throws an error, and 
* suddenly goes to catch section. 
* a catch section is a section for how to handle the expected error. for example, we are in an ATM and want to withdraw 5000, but we have 2000. a try section runs it and says if 
* balance is less than withdraw, then throw an error of insufficient balance and catch. then control directly and immediately goes for catch and catch will handle the rest, by 
* -returning the whole program OR offering a new option OR retrying the whole program OR going to main MENU or anything we want. 
*
*/


int main()
{
    int balance = 2000;
    int withdraw = 1000;
    
    try{
        if(withdraw > balance){
            throw std::runtime_error("Insufficient balance!");
        }
        balance -= withdraw;
        std::cout << "Withdrawn money: " << withdraw << "  New Balance " << balance << std::endl;
    }
    catch(const std::runtime_error&  error){
        std::cout << error.what() << std::endl;
        std::cout << "You have " << balance << " TL available.\n";
        std::cout << "Would you like to withdraw "  << balance << " TL instead?[Y/N]: ";
        char choice;
        std::cin >> choice;
        if(choice == 'Y' || choice == 'y'){
            int temp = balance;
            balance -= balance;
            std::cout << "Withdrawn money: " << temp << "  New Balance " << balance << std::endl;
        }else if(choice == 'N' ||  choice == 'n'){
            std::cout << "Returning...\n";
        }else{
            std::cout << "Invalid Choice. Returning...\n";
        }  
     }
    return 0;
}