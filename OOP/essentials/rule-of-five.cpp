
// Rule of 3 | Law of 3 | Big 3
// Rule of 5 | Law of 5 | Big 5

// Rule of 3 is: whenever we are creating a class, whenever, we create either of a construcotr, destructor, copy constructor, we should create all of them. 

// Rule of 5 is = the rule of 3 + the move constructor and move assignment constructor. 

#include<iostream>

class array{
    public:
            std::string name_;
            int data;
        
        // Rule of 3
        // constructor
        array(){
            std::cout << "Constructed\n";
            name_ = "Array";
            data  = 10;
        }

        // destructor
        ~array(){
            std::cout << "Destructed\n";
        }

        // copy constructor
        array(const array& other){
            std::cout << "Copy Constructed\n";
            name_ = other.name_;
            data = other.data;
        }
        
        //The rule of 5
        // Move constructor
        array(array&& source){
            std::cout << "Move Constructed\n";
            if(this != &source){
                name_ = source.name_;
                source.name_ = "";
                data = source.data;
                source.data = 0;
            }
        }

        // Move assignment constructor 
        array& operator=(array&& source){
            if(this != &source){
                std::cout << "Move Assignment Constructed\n";
                name_ = source.name_;
                source.name_ = "";
                data = source.data;
                source.data = 0;
            }
            return *this;
        }


        // print
        void print() const{
            std::cout << name_ << " " << data << " \n";
        }

};


int main(){

    array a1;
    a1.print();
    array a2 = a1;
    a2.print();
    array a3 = std::move(a1);
    std::cout << "A1: "; a1.print();
    std::cout << "A3: "; a3.print();

}


/*
My question: 
    when I create a custome move constructor in cpp, and I get it using std::move(something),
    how it goes to my move constructor instead of standard lib. is it coz compiler first seeks in our code first and then goes externally.
    and also, the sign of copy const and move const is same except for an && twice in param, does compiler understand the move constructor coz of && ?

    No, compiler do see the std::move from <utility> and goes with that and sees there is a type array which is a1 as param, so it comes to inside the class and seeks for constructors. 
    Step one calls move from utility to cast the object into an rvalue reference
    Step two calls the move constructor from your class using that rvalue reference

    and the second ans: && is exactly right. compiler does only know that which one is move constructor from &&
*/