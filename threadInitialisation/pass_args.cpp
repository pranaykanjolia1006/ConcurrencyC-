#include<iostream>
#include<thread>
#include <chrono>
using namespace std;

void print(int a, string msg) {
    this_thread::sleep_for(chrono::milliseconds(2000));
    cout << a << " " << msg << "\n";
}

int main() {
    // pass the function name first 
    // then the args
    std::thread t(print, 5, string("hello"));   

    t.join();
    // if we don't write this join statement
    // then the t thread is destroyed using destructor
    // and terminate function is called of t 
    // which result in SIGABRT signal to abort exception
    // so in c++ if the main thread exection is done, 
    // it tries to stop all the other running threads

    return 0;
}

