#include <iostream>
using namespace std;

// Dynamic Dispatch
/*
* A dynamic dispatch solves the problem of functions that are going to be called in compile time. it means, it decides which implementation of a function should run in runtime.  
* In cpp, when we inherite for more and we have more than one member function with same signature, in there the compiler does not know which one to run, so it can run the functions we dont want. 
* we can solve this by making base class function as virtual. a virtual function is a function whose codes and implementation is selected in runtime rather than compile time.
* when we make the base class' member function as virtual, the other derived classes same name member function gets virtualized automatically which means its implementation is 
* -going to be selected in runtime. override is just a second verification. it asks compiler that I am going to override a function in base class, verify my that I am true. 
* 
* **IMPORTANT: when we have a class Animal and Dog which is inherited from Animal. both of them has a member function void speak(). suppose we have Dog dog and then a pointer 
* -Animal* ptr = &dog, in here, if base function is not virtual, the compiler will run the speak function of type of pointer which is Animal*. if it is virtual, then the compiler
* -will run the function of dynamically alocated one which is dog. Animal* ptr = &dog, or Animal* ptr = new Dog. this is the problem that Dynamic Dispatch solves, it coordinates
* compiler to see the actual dog function using a vtable and vptr. 
*.
* NOTHING makes the functions invisible. for example, making a function does not tell compiler to not run it, it only says only select the code of these functions in runtime. 
* if a base is virtaul, then again we can do Animal animal; animal.speak() which runs the actual Base Animal's function. 

*/

class Animal {
public:
    virtual void speak() {
        cout << "Animal speaks\n";
    }
};

class Dog : public Animal {
public:
    void speak() {
        cout << "Dog barks\n";
    }
};

class Puppy : public Animal{
public:
    void speak(){
        std::cout << "Puppy pups\n";
    }

};

int main() {
    Dog dog;
    Animal anim;
    Puppy p1;
    Animal* ptr = &p1;

    ptr->speak();
    anim.speak();    
}
