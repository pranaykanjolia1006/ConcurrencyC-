#include<iostream>
#include<thread>

std::timed_mutex mtx;

void printHello() {

    if (mtx.try_lock()) {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " got the lock"<<std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(5));
        std::cout<<"Thread::"<<std::this_thread::get_id()<<" is releasing the lock"<<std::endl;
        mtx.unlock();
    } else {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " not able to acquire the lock"<<std::endl;
    }

}

void tryToAcquireLock() {

    int timeInSeconds = 3;
    if (mtx.try_lock_for(std::chrono::seconds(timeInSeconds))) {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " got the lock after waiting for few seconds"<<std::endl;
        mtx.unlock();
    } else {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " didn't the lock after waiting for "<< timeInSeconds<< " seconds"<<std::endl;
    }

    timeInSeconds += 10;
    if (mtx.try_lock_until(std::chrono::steady_clock::now() + std::chrono::seconds(timeInSeconds))) {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " got the lock after waiting for few more seconds"<<std::endl;
        mtx.unlock();
    } else {
        std::cout<< "Thread::"<< std::this_thread::get_id()<< " didn't the lock after waiting for "<< timeInSeconds << " seconds in total"<<std::endl;
    }


    // try_lock_for & try_lock_until both are the same only
    // They make the thread to wait until the deadline is reached
    // try_lock_for takes the relative time which is 10 seconds 20 seconds
    // try_lock_until takes the actual time like time.now() etc.

}


int main() {

    std::thread t1(printHello);
    std::thread t2(tryToAcquireLock);


    t1.join();
    t2.join();

}