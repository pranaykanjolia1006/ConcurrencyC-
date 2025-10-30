#include<iostream>
#include<thread>

std::mutex mtx;
std::condition_variable isTrue;
bool ready = false;


// when we use wait 
// thread checks for the predicate, if false
// releases the lock and goes to the wait queue
// would only wake up when someone notifies
// not even if the lock is free and the predicate is set to true


// when the notify is called
// thread wakes up from the wait queue and comes to 
// try-to-acquire-mutex queue
// if got the lock , again checks for the predicate
// if predicate is true, continues the task
// if predicate is false, releases the lock and goes to the wait queue


void waitingForTrue() {
    std::unique_lock<std::mutex> lock(mtx);
    isTrue.wait(lock, [] {return ready;});
    std::cout<<"Thread::"<<std::this_thread::get_id() <<" has got the condition as true"<<std::endl;
}

void makeItTrue () {
    std::unique_lock<std::mutex> lock(mtx);
    ready = true;
    isTrue.notify_all();
    std::cout<<"Thread::"<<std::this_thread::get_id()<<" has make it True & notified the slept threads"<<std::endl;
}

int main() {
    std::thread t1(waitingForTrue),t2(makeItTrue);

    t1.join();
    t2.join();
    std::cout<<"Threads exec is over"<<std::endl;
}