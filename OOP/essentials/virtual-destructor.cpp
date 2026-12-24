#include <iostream>
using namespace std;

// Virtaul Destructor
/*

* THE REASON WE CANNOT HAVE A VIRTAUL CONSTRUCTOR DEPENDS ON FUNCTIONALITY OF A CONSTRUCTOR.
* a constructor should: take memory properly for objects size, init them, and create the object. 
* But a virtaul is means run it only in runtime, but how does an object going to be created at runtime even before there is nothing exist. 
* this will create serious risks and undefinded behaviors and compilation error.
*.
*.
*.
*.
* Let's explain this with an example:
* Imagine there is a company which has an Employee and Developer. a developer is an employee + other additional skills and resources, like laptop, secret keys and access to them.
* Employee base class and Developer is derived class
* Now, the company wants to fire the developer but before developer leaves, it should go with a cleaning process. 
* 1- The company should take laptops and other resources back
* 2- company should revoke access to the compnaies data and systems. 
* 3- THE COMPANY SHOULD TAKE BACK THE RESOURCES A NORMAL EMPLOYEE HAS, LIKE ID, PAY THE RMAINING CHECK, ETC... 
* This should be the exact same way that a program polymorphismized in cpp do the cleaning up the memory process. 
* we make the destructor virtaul so the right cleaning up method selected in runtime with selecting them with right type. 
*.
* A virtual destructor tells C++: "Even if you're deleting this object through a base-class pointer, identify its actual type and perform the complete destruction process."
*/

class Employee {
public:
    virtual ~Employee() {                    // virtaul tells the program to run the right destructor of right type so a good cleanup to be done. 
        cout << "Employee cleanup\n";       // if it was not virtual, it will only cleanup the employee section, the laptop, keys... would remain. 
    }
};

class Developer : public Employee {
public:
    ~Developer() {
        cout << "Developer cleanup\n";
    }
};

int main() {
    Employee* person = new Developer();
    delete person;
}

/*  O/P: first clean being a dev and then clean being an employee. 

    Developer cleanup
    Employee cleanup

*/
