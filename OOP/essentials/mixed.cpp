#include<iostream>
#include<string>
#include<ostream>





// CLASS DOG

class Dog{
    private:
        std::string secret_skill;
        // Dogs position on planet earth
        int x;  
        int y;
        int z;
        inline static int count = 0;

    public:
        Dog();
        Dog(std::string skill, int, int, int);
        Dog(const Dog& other);
        Dog& operator=(const Dog& rhs);
        ~Dog();
        void bark();
        void set_skill(std::string skill);
        void set_Position(int x, int y, int z);
        void get_Positon() const;
        std::string get_skill() const;
        friend std::ostream& operator<<(std::ostream& os, const Dog& d);
        Dog& operator+(const Dog& other);
        void get_count(){
            std::cout << "count: " << count << std::endl;
        }
    
    protected:
         int age;
};

// Constructor without param
Dog::Dog() : x(0), y(0), z(0){
    std::cout << "Object Constructed\n";
    count++;
}

//Custom Constructor with param
Dog::Dog(std::string skill, int x_axis, int y_axis, int z_axis) : secret_skill(skill), x(x_axis), y(y_axis), z(z_axis){
    std::cout << "Object Constructed(constructed with param)\n";
    count++;
}


// Copy constructor
Dog::Dog(const Dog& other){
    std::cout << "Copy Constructor\n";
    secret_skill = other.secret_skill;
    x = other.x;
    y = other.y;
    z = other.z;
    count++;
}

// Copy Assignment
Dog& Dog::operator=(const Dog& rhs){    // rhs -> right hand side
    std::cout << "Copy Assignment Constructor\n";
    secret_skill = rhs.secret_skill;
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
}

// Destructor
Dog::~Dog(){
    std::cout << "Object Destructed\n";
    count--;
}

void Dog::bark(){
    std::cout << "bark! bark!\n";
}

void Dog::set_skill(std::string skill){
    secret_skill = skill;
}

void Dog::set_Position(int x, int y, int z){
    this->x = x;
    this->y = y;
    this->z = z;
}

std::string Dog::get_skill() const{
    return secret_skill;
}

void Dog::get_Positon() const{
    std::cout << x << "." << y << "." << z << std::endl;
}

// Operator << to print
std::ostream& operator<<(std::ostream& os, const Dog& d){
    std::cout << d.secret_skill << " " << d.x << "." << d.y << "." << d.z <<  std::endl;
    return os;
}

// + Operator
Dog& Dog::operator+(const Dog& other){
    x = x +  other.x;
    y = y +  other.y;
    z = z +  other.z;
    return *this;
}


//CLASS HUSKY;
class Husky : public Dog{
    private:
        std::string secret_voice;
    public:
        Husky(){
            std::cout << "Husky Constructed\n";
        }
        ~Husky(){
            std::cout << "Husky Destructed\n";
        }
        
};


class Golden : protected Dog{
    private:
        std::string special_talent;
    public:
        Golden(){
            std::cout << "Golden Constructed\n";
        };
        ~Golden(){
            std::cout << "Golden Destructed\n";
        };
        void get_age_from_Dog_protected_inside_class_Golden_coz_age_is_inaccessible_from_outside_of_class_Golden(){
            age = 5;
            std::cout << "age: " << age << std::endl;
        }
};

class Popy : private Dog{

    private:
        std::string popy_jmp;
    public:
        Popy() : Dog("Popy Jumps", 12, 13, 15){
            age = 25;
            std::cout << "Popy Constructed\n" << std::endl;
            std::cout <<"age: " <<  age << std::endl;
            bark();
        }
        ~Popy(){
            std::cout << "Popy Destructed\n";
        }
};


// DYNAMIC DISPATCH

class Base{
    public:
        Base(){
            std::cout << "Base Constructed\n";
        }
        ~Base(){
            std::cout << "Base Destructed\n";
        }
        virtual void MemberFunc(){
            std::cout << "BASE::MEMBER_FUNCTION\n";
        }

};


class Derived : public Base{
    public:
        Derived(){
            std::cout << "Derived Constructed\n";
        }
        ~Derived(){
            std::cout << "Derived Destructed\n";
        }
        void MemberFunc() override {
            std::cout << "Derived::MEMBER_FUNCTION\n";
        }
};



int main()
{
    // Dog d1;
    // d1.set_Position(12, 55, 89);
    // Dog d2("High jump", 34, 12, 33);
    // std::cout << d2;
    // d1.set_skill("Dance");
    // std::cout << d1;      
    // Dog d3 = d2;
    // std::cout << d3;
    // d3 = d2+d1;
    // std::cout << d3;
    // d3.get_count();
    // Husky h1;
    // h1.bark();
    // h1.get_count();
    // h1.set_skill("HUSKY Special talent");
    // // std::cout << h1;
    // Golden g1;
    // g1.get_age_from_Dog_protected_inside_class_Golden_coz_age_is_inaccessible_from_outside_of_class_Golden();
    // Popy p2;
    // // p2.bark(); 
    // Husky h2;
    // h2.bark();



    Base* instance = new Derived;
    instance->MemberFunc();
    delete instance;



    return 0;
}