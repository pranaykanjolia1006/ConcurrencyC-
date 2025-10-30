#include<iostream>
#include<thread>


std::mutex mtx;
int counter = 0;

void increment() {
    for(int i=0;i<100;i++) {
        mtx.lock();
        std::cout << "ThreadId::" << std::this_thread::get_id() <<std::endl;
        counter++;
        mtx.unlock();
    }
}

void justTriesToGetLock() {
    if (mtx.try_lock()) {
        std::cout<< "Lock acquired by Thread::"<<std::this_thread::get_id()<<std::endl;
        mtx.unlock();
    } else {
        std::cout<< "Thread::"<<std::this_thread::get_id()<<" not able to acquire lock"<<std::endl;
    }
}

int main() {
    std::thread t3(justTriesToGetLock);
    std::thread t1(increment);
    std::thread t2(increment);
    

    t1.join();
    t2.join();
    t3.join();
    std::cout<<counter<<std::endl;
}