
// Copy Constructor & Copy Assignment
// C++ gives a free constructor, destructor, copy constructor, copy destructor, and copy assignment operator. However, it will cost us critical bugs in various ways while building something. 
// In here, we will see them, what are the bugs, and how we can prevent them. 

#include<iostream>
#include<string>

class student{
    private:    
        std::string name;
        int id;
    public:
        void set_name(std::string name_, int id_){
            name = name_;
            id = id_;
        }
        void print()const{
            std::cout << "Name: " << name << " ID: " << id << std::endl;
        }
};


class array{
    private:
        int *data;
    public:
        // in here, if we dont have any custom constructor, compiler's free defualt constructor has no idea about what to do with it. so we need to define that we need an array in heap. 
        array(){
            std::cout << "Custom Copy Constructor\n";
            data = new int[10];
            for(int i = 0; i<10; i++){
                data[i] = i*i;  // fills array by i^2
            }

            // let's print it directly in here. 
            for(int i = 0; i<10; i++){
                std::cout << data[i] << " ";
            }
            std::cout << std::endl;
        }

        // custom destructor
        ~array(){
            delete []data;
        }


        // custom copy constructor          // actually, we did a deep copy here. but defualt copy constructor will be shwallow copy. 
        array(const array& other){ // you can give anything instead of other
            std::cout << "Custom Copy Constructor\n";
            data = new int[10];
            for(int i = 0; i<10; i++){
                data[i] = other.data[i];
            }
            for(int i = 0; i<10; i++){
               std::cout << data[i] << " ";
            }
            std::cout << std::endl;
        }

        // custom copy assignment
        array& operator=(const array& other){   // a2 = a1; not array a2 = a1;
            std::cout << "Custom Copy Assignment\n" <<std::endl; 
            if(&other == this){       // if a1 = a1, a2 = a2; return object itself
                return *this;   
            }
            delete [] data;     // we delete this becuase the object may have its resources from constructor, e.g. array a2. so we dont want anything and then reassign that with a1;
            data = new int[10];
            for(int i = 0; i<10; i++){
               data[i] = other.data[i];
            }
            return *this;
        }

};



int main()
{
    student s1;     // In here, we dont have any constructor right now, so the compiler will use the defualt constructor of cpp. 
    s1.print();     // prints nothing, since defualt constructor will init a string to null. But what we have an int. lets add int add in class
                    // we added a new var, int id. now, we cannot know what cpp defualt constructor will init the id with.
    s1.set_name("Jawid", 12);
    s1.print();     // this prints Name: Jawid ID: 12;
    // at the same time, there is a default destructor which destroys the objects once it reaches the end of scope.

    // lets use defualt copy constructor
    student s2 = s1;    // this will literally inits the s2 with Jawid and ID 12. // uses defualt copy constructor
    s2.print();         // o/p: Name: Jawid ID:12

    // copy assignment;
    student s3; // creates the object. uses normal defualt constructor, not copy. 
    s3 = s2;        // used defualt copy assignement here, not def. copy constr. 
    s3.print(); // same O/P as s1, s2;

    // As we can see, there is no problem for us to use the compilers free defualt constructors and destructors. 
    // So, do we really need custom copy constructors, or constructors? well, I think so yes. 
    // here is the trick, what if we have an array allocated dynamically?
    // let's create an array class and check it out. 

    array a1;   // creates the object, allocated mem in heap and fills it. 

    // but let's run the valgrind. 
    
    /*
     -- make valgrind I ran:
        ==5404== HEAP SUMMARY:
        ==5404==     in use at exit: 40 bytes in 1 blocks
        ==5404==   total heap usage: 3 allocs, 2 frees, 74,792 bytes allocated
        ==5404== 
        ==5404== 40 bytes in 1 blocks are definitely lost in loss record 1 of 1
        ==5404==    at 0x48545F3: operator new[](unsigned long) (vg_replace_malloc.c:730)
        ==5404==    by 0x4002652: array::array() (main.cpp:31)
        ==5404==    by 0x40023F4: main (main.cpp:73)
        ==5404== 
        ==5404== LEAK SUMMARY:
        ==5404==    definitely lost: 40 bytes in 1 blocks
        ==5404==    indirectly lost: 0 bytes in 0 blocks
        ==5404==      possibly lost: 0 bytes in 0 blocks
        ==5404==    still reachable: 0 bytes in 0 blocks
        ==5404==         suppressed: 0 bytes in 0 blocks
    

        ** in here,  can you see something, it says 40 bytes difinitely lost, coz no one freed the memory. we can see that when we allocate a mem in heap, defualt destructor has 
           no rights to destroy that. That means, we need to have custom destructor. 
    
    */

    // now, we handled const. and dest. 
    // let's go with copy construc and destr. 
    array a2;
    a2 = a1;    // Custom Copy assignment runs;
    // Custom Copy Constructor
    // 0 1 4 9 16 25 36 49 64 81 
    // free(): double free detected in tcache 2
    // make: *** [Makefile:9: run] Aborted

    // we can see that there is a double free detected error. what is that? it means, we had a 10 int for a1, and we pointed to a2 with same data pointer, it is literally 
    // something like a1.data = a2.data; in here, the destructor deletes a1 and then goes to delete a2, how we can delete something that doesnt exist, so there is a double 
    // free. for handling these kind of shits, we need custom copy constructor. 

    // we added custom constr. so we handled the problem. 


    return 0;
}
