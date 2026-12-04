//...
//.
//../

// Freinds 
// This is a type of declaration that a particular function or class UDT can access the data of some other udt that are not supposed to be accessed. 
// Using friends are highly motivated to be reduced which can open some critical misbehaved relationship. 
// Friends can be used a lot in Operator Overloading functions. 
#include<iostream>

class securityInfo{

        friend class userdefinedtype;      // in here, userdefinedtype class is now a friend of securityInfo which can access and modify the password. 
    private:
        int password;
    public:
        securityInfo() : password(1234){}   
};

class userdefinedtype{
    private:
        int private_member;
        securityInfo s1;
    public:
        userdefinedtype() : private_member(10){}
        friend void printInfo_as_a_friend(userdefinedtype u);
        void modify_Password(int newPassword){
            s1.password = newPassword;
            std::cout << "Password Modified\n";
        }
        void printSecurityInfo(){
            std::cout <<"New password: " <<  s1.password << std::endl;
        }

};


// void printInfo(userdefinedtype u){
//     std::cout << u.private_member << std::endl;     // we will get error of member private_member is inaccessible which is true.
// }

void printInfo_as_a_friend(userdefinedtype u){
    std::cout << "As a friend: " << u.private_member << std::endl;
}



int main()
{
    userdefinedtype u;
    u.modify_Password(56789);
    u.printSecurityInfo();
    printInfo_as_a_friend(u);



    return 0;
}