#include<iostream>
#include<set>
#include<string>


// Has Substring Anagram : returns true if a target anagram is existing in a given string else false
// Time = O(nk) where k is time of check of two sets if they are eqaul
// Space = O(k) coz k extra space will be ocupied
bool has_substring_anagram(std::string s, std::string anagram){
    int k = anagram.length();
    std::set<char> set1;
    for(int i = 0; i<k; i++){
        set1.insert(s[i]);
    }
    std::set<char> other(anagram.begin(), anagram.end());
    if(set1 == other){
        return true;
    }
    for(int i = 0; i<s.length()-k; i++){
        set1.erase(s[i]);
        set1.insert(s[i+k]);
        if(set1 == other){
            return true;
        }
    }
    return false;
}




int main()
{
    std::string s = "greyhounds", anagram = "joy";
    if(has_substring_anagram(s, anagram)){
        std::cout << "An anagram of '" << anagram << "' exists within '" << s << "' " << std::endl;
    }else{
        std::cout << "An anagram of '" << anagram << "' DOES NOT exists within '" << s << "' " << std::endl;
    }

    return 0;
}