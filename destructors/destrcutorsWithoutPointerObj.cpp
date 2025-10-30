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
    Person person;
    person.id = "123";
    person.name = "Pranay";

    cout<< person.id<< " "<<person.name<<endl;

    // person is allocated on stack , so it
    // would be deleted by itself and destructor would
    // be called on its own
}



