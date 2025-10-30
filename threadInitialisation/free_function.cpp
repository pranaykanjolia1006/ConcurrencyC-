#include<iostream>
#include<thread>
using namespace std;

void task() {
    cout<< "Hello there:";
}


int main() {
    thread t(task); // NEW THREAD IS CREATED
    t.join(); // main thread is wating for the new thread to finish;
    return 0;
}








