#include<iostream>
#include<thread>

std::recursive_mutex mtx;


void helloWorld() {
    for (int i=0;i<100;i++)
        mtx.lock();
    
    std::cout << std::this_thread::get_id() <<std::endl;
    std::cout<<"This function just prints Hello World"<<std::endl;

    for (int i=0;i<100;i++)
        mtx.unlock();
}


int main() {
    std::thread t1(helloWorld);
    std::thread t2(helloWorld);
    t1.join();
    t2.join();
}