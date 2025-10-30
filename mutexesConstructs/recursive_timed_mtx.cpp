#include<iostream>
#include<thread>



std::recursive_timed_mutex mtx;


void printHelloWorld()  {

    for (int i=0;i<10;i++) {
        mtx.lock();
    }
    
    
    for (int i=0;i<10;i++) {
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        std::cout<< "This is hello world from thread::" << std::this_thread::get_id() <<std::endl;
        mtx.unlock();
    }
    std::cout<< "Thread::"<< std::this_thread::get_id()<<"has unlocked the mtx variable"<<std::endl;
}

void tryingToAcquireLock() {
    int timeInSeconds = 10;
    if (mtx.try_lock_for(std::chrono::seconds(timeInSeconds))) {
        std::cout<<"Thread::"<< std::this_thread::get_id() << " got the lock after waiting for few seconds" << std::endl;
        mtx.unlock();
    } else {
        std::cout<<"Thread::"<< std::this_thread::get_id() << " didn't got the lock after waiting for " << timeInSeconds <<  " seconds" << std::endl;
    }

    timeInSeconds += 50;
    if (mtx.try_lock_until(std::chrono::steady_clock::now() + std::chrono::seconds(timeInSeconds))) {
        std::cout<<"Thread::"<< std::this_thread::get_id() << " got the lock after waiting for few more seconds" << std::endl;
        mtx.unlock();
    } else {
        std::cout<<"Thread::"<< std::this_thread::get_id() << " didn't got the lock after waiting for " << timeInSeconds <<  " seconds in total" << std::endl;
    }

    // try_lock_for & try_lock_until both are the same only
    // They make the thread to wait until the deadline is reached
    // try_lock_for takes the relative time which is 10 seconds 20 seconds
    // try_lock_until takes the actual time like time.now() etc.
}

int main() {

    std::thread t1(printHelloWorld);
    std::thread t2(tryingToAcquireLock);

    t1.join();
    t2.join();
    
}



