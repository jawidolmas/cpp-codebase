#include<iostream>

// Virtaul Inheritance

/*
* As we all know that, in big codebases the multiple inheritance is highly avioded to keep the simplicity and an unambigous codebase. today, we will talk about a problem that multiple
* -inheritance. the AMBIGOUS. 
* Before everything else, we need to understand that how a compiler understands the multiple inheritance. in our example, we have a base class Player and Energy which is inherited 
* -from Player publically as well as Guns. think of this an engine for a video game. we have another class, and it is inherited from Energy and Guns, not directly Player. 
* This is literally a diamond problem. now, what compiler does in here? COMPILER copies the Player once for Energy and one more time for Guns. so, in here we now do have a two copy
* -of Player. now the Person can reach the x and y as its public. but how? actaully which x and y? we have two x and y copies created for Energy and Guns seperately. 
* This is the exact problem MULTIPLE INHERITANCE creates. its abmigous for cimpler to reach x or y coz compiler cannot guess which one to go. undefined behavior. 
*-
* For solving this we have virtual inheritance. 
*-
* Though it is not such a thing, but the idea is same: we know about #pragma once, which we use in header files. it means, define the header file only once, sometimes a header file can 
* be called more than once in different src files. #pragma once pervents re-defining of the header file so to aviod duplicates of same file and AMBIGOUS actions. 
*-
* The VIRTUAL INHERITANCE is the exactly same idea. it says the compiler that only and only take one copy of BASE CLASS. never duplicate it. 
*-
* This way, the compiler knows who the Person is trying to modify or access. 
*-
*-
* As a c++ programmer, I highly motivate you guys to not use multiple inheritance. However, if you have to use it, then be careful and use it carefully. even you "Jawid!";



*/



class Player{
    public:
        Player(){
            std::cout << "Player::Constructor\n";
        }
    public:
        int x{4}, y{12};     // position
};

class Energy : virtual public Player{               // if not virtual, then AMBIGOUS action by mutilple inheritance. 
    public:
        Energy(){
            std::cout << "Energy::Constructor\n";
        }
    private:
        int energy_left;
};

class Guns :virtual public Player{
    public:
        Guns(){
            std::cout << "Guns::Constructor\n";
        }
    private:
        int number_of_guns;
};


class Person : public Energy, public Guns{
    public:
        Person(){
            std::cout << "Person::Constructor\n";
        }
};  


int main()
{   
    Person p1; 
    std::cout << p1.x << std::endl;

    return 0;
}