//...
//
//
//The explicit keyword:
// can only be used in: 
// Constructors (converting constructors)
// Conversion operators (e.g., explicit operator bool() const;)
// In C++, any constructor that can be called with a single argument acts as an implicit conversion rule. 
// If you don't mark it explicit, the compiler will silently convert types behind your back.
// for example, if we have a constructor of MyClass(int) and then we create an object like MyClass c1(50.125430f), compiler is completely okay with that and converts the type from float to int. 
//   It can never be used on destructors or regular member functions.
// A destructor takes no arguments and cannot perform implicit type conversions.
//  There is no ambiguity for the compiler to prevent, so putting explicit on ~MyClass() is a syntax error.

// Generally using explicit keyword is recommended to avoid compiler to guess.
#include<iostream>

class udt{
    private:
        int data;
    public:
        explicit udt(int);
        void print()const;
};

udt::udt(int i ){
    data = i;
}

void udt::print() const{
    std::cout << data << std::endl;
}


int main()
{
    udt u1 = 500;   // gives an error of no suitable constructor. coz we are very explicite that we only accept int, but 500 is int. why error?
                   //  well, compiler uses copy initialization in here to create a brand new obj, so it Implicitly convert the integer 500 into a temporary udt object using udt(500). and converts it back to 
                   //  int as step 2. as we defined explicit, compiler fails to do the step one. 

    udt u2(500);    // correct;
    udt u3{600};   //  correct;

    u2.print();   // prints 500
    u3.print();  //  prints 600
    return 0;
}