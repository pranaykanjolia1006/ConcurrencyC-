#include<iostream>
#include<thread>
using namespace std;


class Worker {
    public:
        void doWork(int x) {
            cout << "Printing:"  << x << endl;
        }
};

int main() {
    Worker w;
    // a reference to the variable needs to be passed
    // as the doWork first arg is always a this which is a instance to the class defined
    // &Worker::doWork => this is a pointer to the member function
    thread t(&Worker::doWork, &w, 20);
    t.join();
    return 0;
}



