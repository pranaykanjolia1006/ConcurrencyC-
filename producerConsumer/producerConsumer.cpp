#include<iostream>
#include<thread>

int counter = 0;
int capacity = 10;
std::mutex mtx;
std::condition_variable lessThanCapacity;
std::condition_variable quantityAvailable;


void produce() {
    for (int i=0;i < 20;i++, std::this_thread::sleep_for(std::chrono::milliseconds(200))) {
        std::unique_lock<std::mutex> lock(mtx);
        lessThanCapacity.wait(lock, [] {return counter < capacity;});
        counter++;
        std::cout<<"Current available quantity is "<< counter <<std::endl;
        std::cout<<"Thread::"<< std::this_thread::get_id()<< " increased the available quantity by 1"<<std::endl;
        quantityAvailable.notify_one();
    }
}

void consume() {
    for (int i=0;i < 15;i++, std::this_thread::sleep_for(std::chrono::milliseconds(400))) {
        std::unique_lock<std::mutex> lock(mtx);
        quantityAvailable.wait(lock, [] {return counter != 0;});
        counter--;
        std::cout<<"Current available quantity is "<< counter <<std::endl;
        std::cout<<"Thread::"<< std::this_thread::get_id()<< " decreased the available quantity by 1"<<std::endl;
        lessThanCapacity.notify_one();
    }
}


int main() {
    std::thread producer(produce);
    std::thread consumer(consume);

    producer.join();
    consumer.join();
}