#include<iostream>

// Inheritance

// **Comments are important, read them if you need**
/*
* Inheritance is actually a tree where parent(Base Class) has children(Derived class) that they have 'is-a' relationship. 
* Every human in this world has a mom and dad, then you, then your son and daughter and so on..., in here, you can access to anything coming from your dad and mom which is Base Class
* and you have a direct 'is-a' type of relationship with them. This is literally the inheritance.
*
* For example, there is so many type of dogs, but dogs in general, have similar features regradless 0f their type. They all can bark, walk and etc... In here we can have a class 
* Dog and other dog types can inherite from class Dog, which they can access to functions and members of the Dog.
*
* We need to note that: when a class inherites from a base class, the constructor of base class will run and init the members before the derived class' members initialized and constructor.
* for example in our example, when we do Husky husky, the constructor of Dog-Base Class and member init run first, then the member init and constructor of Husky run next.
* **Note: This order will change in virtual inhereted classes which mostly run first. We will see it later in this series. 
* In protected members, if we have protected: int age; we cannot reach the age with doing Golden dog; dog.age, outside the class. we can only access to that inside the class.
* Private members of a base class will never ever be accessible, no matter if inheritance is public, protected or private. The important note is that private members gets initialized 
* but not accessible, initialization is different from access and modification. 
*
* **VERY IMPORTANT: We said that protected is accessible only inside the derived class. not outside. in our example, if we have protected: int age; the golden can reach inside within class.
* But if a golden has an object of Dog, like Dog dog1 inside golden, dog1.age; will create a compiler error. This is weird becuase age is the member of Dog itself, but being member doesnt mean 
* it is accessible from everywhere. if dog1.age would work, then our own policy that protected members only and only works inside the class would fail. 
* The same works for private too. if we have a private member secretDog, and inside Golden, we have a Dog dog1, dog1.secretDog will create an ERROR. again "Being member does not mean being accessible any where"

*/


class Dog{  // Base Class
    public:
        Dog(){
            age = 3; secretDog = 2515;
            std::cout << "Constructor of Base - Dog\n";
            std::cout << "AGE: " << age << std::endl;
            std::cout << "Secret: " << secretDog << std::endl;
        }
        float x, y; // thier location in world. 
        void bark(){
            std::cout << "Bark! Bark!\n";
        }
        void walk(){
            x++;
            y++;
        }
    private:
        int secretDog;
    protected:
        int age;
};

// A type of dog, Golden
class Golden : public Dog{  //.. Derived publically from class Dog
    public:
        float z;
        Golden(){
            z = 0;
            std::cout << "Constructor of Golden\n";
            age = 5;                                    // OK
            std::cout << "AGE: " << age << std::endl;
            // std::cout << "Secret: " << secretDog << std::endl; // EROR: inaccessible
        }
};

// Another type of dog
class Husky : public Dog{

};

int main(){

    Dog dog;
    dog.bark();
    Golden dog1;
    // dog1.age;       // NOT OK
    dog1.bark();
    Husky husky;

    return 0;
}
