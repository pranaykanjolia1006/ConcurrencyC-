#include<iostream>
#include<thread>

// unique lock provides the functionality to automatically acquire and release the lock on the mutex variable
// unique lock also provides the functionality to acquire the lock multiple times
// unique lock also provides the fuunctionality to use defer locking in which we manually acquire and release the lock
// if we use defer locking we can also use the other APIs try lock for and try lock until try_lock
// basically it behaves as the recursive_timed_mutex

std::mutex mtx;

void doSomething() {
    for(int i=0;i<10; i++, std::this_thread::sleep_for(std::chrono::seconds(2))) {
        std::unique_lock<std::mutex> uniqueLock(mtx);
        std::cout<<"Thread::"<<std::this_thread::get_id()<< "is iterating on counter "<< i <<std::endl;
    }
}

void deferLockingExample() {
    std::unique_lock<std::mutex> uniqueLock(mtx, std::defer_lock);
    uniqueLock.lock();
    std::cout<<"Thread::"<<std::this_thread::get_id()<<" is printed using defer locking" <<std::endl;
    uniqueLock.unlock();
    std::cout<<"Thread::"<<std::this_thread::get_id()<<" has unlocked the thread"<<std::endl;
}



int main() {

    std::thread t1(doSomething);
    std::thread t2(doSomething);
    std::thread t3(deferLockingExample);

    t1.join();
    t2.join();
    t3.join();

}