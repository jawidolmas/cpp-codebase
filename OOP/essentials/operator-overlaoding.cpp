// Operator Overlaoding
// There are majority of usual operators that we can use. 
// Sorry for if the code looks unorganized  here. 
#include<iostream>


class Op_Overload{
    private:
        int x;
        int y;
        int z;
    public:
        Op_Overload() = default;
        Op_Overload(int a, int b, int c) : x(a), y(b) , z(c){}

        // addition operator
        Op_Overload operator+(const Op_Overload& O)const{       
            Op_Overload result;
                result.x = x + O.x;
                result.y = y + O.y;
                result.z = z + O.z;
            return result;
        }

        //subruction operator
        Op_Overload operator-(const Op_Overload& O) const{
            Op_Overload result;
            result.x = x  - O.x;
            result.y = y  - O.y;
            result.z = z  - O.z;
            return result;
        }

        // Multiplication  operator
         Op_Overload operator*(const Op_Overload& O) const{
            Op_Overload result;
            result.x = x  * O.x;
            result.y = y  * O.y;
            result.z = z  * O.z;
            return result;
        }

        // division operator
         Op_Overload operator/(const Op_Overload& O) const{
            Op_Overload result;
            result.x = x  / O.x;
            result.y = y  / O.y;
            result.z = z  / O.z;
            return result;
        }

        // unary plus operator
        Op_Overload operator+(){
            return *this;
        }
        
        // unary minus operator
         Op_Overload operator-(){
            return *this;
        }

        // Assignemnt operator
        Op_Overload operator=(const Op_Overload& o){
            x = o.x;
            y = o.y;
            z = o.z;
            return *this;
        }

        // == operator // if inside class, only one O params, if outside class, 2 params
        bool operator==(const Op_Overload& O){
            if(x == O.x && 
               y == O.y &&
               z == O.z){
                return true;
               }return false;
        }

        // We have a print function. we want to get rid of that and we will print our objs using std::cout << 
        // void print(){
        //     std::cout << x << ", " << y << ", " << z << " \n";
        // }
        friend std::ostream& operator<<(std::ostream& os, const Op_Overload& O);


        // Prefix incremeant
        Op_Overload& operator++(){
            x++;
            y++;
            z++;
            return *this;
        }

        // Postfix increment;
        Op_Overload operator++(int a){
            Op_Overload temp = *this;
            ++x;
            ++y;
            ++z;
            return temp;
        }

        // Prefix decrement
        Op_Overload& operator--(){
            x--;
            y--;
            z--;
            return *this;
        }

        // Postfix decrement
        Op_Overload operator--(int a){
            Op_Overload temp = *this;
            --x;
            --y;
            --z;
            return temp;
        }


        // Read the input
        friend std::istream& operator>>(std::istream& os,  Op_Overload& O);
};

// We added this out of the class and as a frined function coz, stream must be left operand. so, inside class, we cannot declare it with two params. too many args 
std::ostream& operator<<(std::ostream& os, const Op_Overload& O){
            std::cout <<O.x << " " << O.y << " " << O.z << " ";
            return os;
        }

// Read the input
std::istream& operator>>(std::istream& is,  Op_Overload& O){
    is >> O.x;
    is >> O.y;
    is >> O.z;
    return is;
}


int main()
{
    Op_Overload o1(1, 2, 3);
    Op_Overload o2(1, 2, 3);
    o1 = o1+o2;
    std::cout << o1 << std::endl;
    o1 = o2-o1;
    std::cout << o1 << std::endl;
    o1 = o1*o2;
    std::cout << o1 << std::endl;
    o1 = o1/o2;
    std::cout << o1 << std::endl;
    if(o1 == o2){
        std::cout << "Objects are equal\n";
    }else{
        std::cout << "Objects are not equal\n";
    }
    std::cout << o1 << std::endl;
    ++o1;    
    std::cout << o1 << std::endl;
    o1++;    
    std::cout << o1 << std::endl;
    --o1;    
    std::cout << o1 << std::endl;
    o1--;    
    std::cout << o1 << std::endl;
    
    return 0;
}