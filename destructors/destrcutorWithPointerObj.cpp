#include<iostream>
using namespace std;



class Person {
    public:
        string name;
        string id;
    
        Person(){}

        ~Person() {
            cout<< "Destructor called";
        }

};


int main() {
    Person *person = new Person();
    person->id = "123";
    person->name = "Pranay";

    cout<< person->id<< " "<<person->name<<endl;
    
    // so we need to explicitly delete the memory 
    // allocated on the heap
    // if memory is on the stack its deleted by itself
    delete person;
}



