#include <iostream>
#include<typeinfo>      // to have a little bit more info about types
// Templates
/*
* Templates helps us to not have different functions of same function with different type. if we need a square(int), then we will do int square(int input), but if we need another one 
* for double, then we need to have another function with a sign of double square(double). 
* In modern C++, we have a new feature that is called Templates. it means, it tells the compiler to be smart enough to understand the code that it will gonna work for any kind of permitives. 
* even functions, and classes. 
* But how does compiler gonna know that? Compiler is not smart by defualt. it only reads the code that is prepared for it. so, when we use a template, compiler copies it with 
* different types. suppose if we have:
-    Template <typename T>
-    T square(T input){return input*input;}
* Then in here, compiler will have a bunch of different type of same functions copy. it will have int type of square, double, as well as float. and anything else needed. 
* thi is called instantiation.  compiler sees what we are looking for and instaints the code we want from the template. 
* Compiler only and only creates a copy or instantiation when a function acutally being called. if we have square<int>, then compiler will only have the int copy of the function
* and no double or float unless it is called. 
* That is how it works. 
*-
* An important thing to note is that in modern c++20, auto replaces the template. THough template is used widely today, but auto works and initiates exactly same as template.  
*-
* We can have multiple params in a template as we do in functions. we use exactly same and we can use object type or non object type like size_t;
* Specialization: Soemtimes, we need some fucntions that same template but different in purpose of the function that we want. for example in float we may have less accuracy then double. 
* in that case, we use another function for double specailly, so we can have the desired result of the function. 
* 1- Partial specialization: You supply a custom version when only some template parameters are fixed, or constrained by a pattern (like pointers, references, or const).
*-means, that if we have a template and then we need to create another one, for different purpose, if we have at least one typename fixed like template <typename T> then it is partial. 
* 2- Full(Explicit) specialization: You supply a custom version when all template parameters are fixed to concrete types/values. In here, when the template starts with template<>, then it 
* is full specialization. 
* LETS UNDERSTAND IT FROM AN EXAMPLE: We want to buy a shoes. there is two choices. COLOR and SIZE. whenever there is at least one choice left, its partial. for example, if we can say the 
* staff that give me size 41 any color, this is partial coz we have at least one choice. template<typename T>. 
* But whenever we dont have any choice to select, its full. for example, when we see the staff give me red color 41 size, they say not left, you dony have choice so you will take any size
* any color. that is full specialization. template<>, no typename choice at all. 
* to see it better that how compiler copies it, visit: cpp insight website. 
*/


template <class T>
T square(T input){
    return input*input;
}

auto square2(auto input){       // c++20
    return input*input;
}

template<typename T1, size_t N>
void foo(T1 input){
    std::cout << input << std::endl;
    std::cout << typeid(N).name() << std::endl;         // returns the name of the type. like i for integer
}


// Dummy types for Color and Size
struct Red {};
struct Blue {};
struct Size42 {};
struct Size40 {};

// 1. Primary template (Color and Size are both open)
template <typename Color, typename Size>
struct Shoe {
    void describe() {
        std::cout << "General shoe: any color, any size\n";
    }
};

// 2. Partial specialization (Color is fixed to Red, Size is still open)
template <typename Size>
struct Shoe<Red, Size> {
    void describe() {
        std::cout << "Red shoe, any size\n";
    }
};

// 3. Full specialization (NO open choices left -> template <>)
template <>
struct Shoe<Red, Size42> {
    void describe() {
        std::cout << "Red shoe, size 42\n";
    }
};


int main() {

    // Intro. single param
    std::cout << square(5) << std::endl;            // returns int
    std::cout << square(5.5) << std::endl;          // returns double
    std::cout << square2(6.44f) << std::endl;       // return float

    // Multiple Params
    foo<int, 5>(5);
    /* 
    * but we have a problem here, we said that the compiler copies the template functions whenever we used that with different types. 
    * suppose I used  foo<int, 5>(5); and also foo<int, 3>(5); and foo<int, 4>(5); In here, compiler creates three copy of same function only for just setting the value of size_t 
    * for different values. This will create a huge ineffeciency. we need to find solutions for that. 
    */

    // Specialization
    Shoe<Blue, Size40> s1; // Primary
    Shoe<Red, Size40>  s2; // Partial (Size40 is still open in template <typename Size>)
    Shoe<Red, Size42>  s3; // Full    (template <>)

    s1.describe();
    s2.describe();
    s3.describe();


    return 0;
}