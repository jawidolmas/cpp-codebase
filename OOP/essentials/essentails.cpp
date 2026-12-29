#include <iostream>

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
* That is how it works. 
* to see it better that how compiler copies it, visit: cpp insight website. 
*/

template <typename T>
T square(T input){
    return input*input;
}


int main() {

    std::cout << square(5) << std::endl;            // returns int
    std::cout << square(5.5) << std::endl;          // returns double
    std::cout << square(6.44f) << std::endl;        // return float
    return 0;
}