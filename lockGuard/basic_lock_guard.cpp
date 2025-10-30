#include<iostream>
#include<thread>

std::mutex mtx;

// lock guard provides the functionality to automatically
// acquire and release the lock on the mutex variable
// no need to manually acquire and release the lock


void doSomething() {
    for(int i=0;i<10;i++, std::this_thread::sleep_for(std::chrono::seconds(2))) {
        std::lock_guard<std::mutex> lockGuard(mtx);
        std::cout<< "Thread::" << std::this_thread::get_id() <<" is iterating over the counter "<< i <<std::endl;
    }
}

int main() {


    std::thread t1(doSomething);
    std::thread t2(doSomething);


    t1.join();
    t2.join();

}