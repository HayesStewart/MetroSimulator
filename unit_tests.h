/*
 *  unit_tests.h
 *  Hayes Stewart
 * 2/12/2025
 *
 *  CS 15 HW 3 MetroSim
 *
 *  This Program is run when compilling and tests all edge cases for the 
 * functions held within passenger, passengerQueue .cpp & h. 
 * For each insertion and remove function there is a test which checks the 
 * functions ability to insert in and remove from empty and full datastructs at
 * various spots.
 * 
 *
 */

#include <cassert>
#include "PassengerQueue.h"
#include "Passenger.h"
#include <sstream>


//checks if passengers can be added without errors
void pq_enqueue(){
    //initializes the test people & queue
    Passenger person1(1, 1, 2);
    Passenger person2(2, 0, 2);
    PassengerQueue queue;
    //adding to vector
    queue.enqueue(person1);
    queue.enqueue(person2);
    //checking if the passengers are in the right spots 
    assert(queue.front().getStartingStation() == person1.getStartingStation());
    queue.dequeue();
    assert(queue.front().getStartingStation() == person2.getStartingStation());
}

//checks if front works with multiple passengers in the vector
void pq_front(){
    //initializes the test people & queue
    Passenger person1(1, 1, 2);
    Passenger person2(2, 0, 2);
    PassengerQueue queue;
    //adding to vector
    queue.enqueue(person1);
    queue.enqueue(person2);
    //checking if fronts data is accurate
    assert(queue.front().getId() == person1.getId());
    assert(queue.front().getEndingStation() == person1.getEndingStation());
    assert(queue.front().getStartingStation() == person1.getStartingStation());
}

//Checks passengerQueues dequeue function and if first is correctly updated
void pq_dequeue(){
    //initializes the test people & queue
    Passenger person1(1, 1, 2);
    Passenger person2(2, 0, 2);
    PassengerQueue queue;
    //adding to vector
    queue.enqueue(person1);
    queue.enqueue(person2);
    queue.dequeue();

    assert(queue.front().getId() == person2.getId());
    assert(queue.front().getEndingStation() == person2.getEndingStation());
    assert(queue.front().getStartingStation() == person2.getStartingStation());
}

//checks size() and its accuracy with full queue
void pq_size(){
    //initializes the test people & queue
    Passenger person1(1, 1, 2);
    Passenger person2(2, 0, 2);
    PassengerQueue queue;
    //adding to vector
    queue.enqueue(person1);
    queue.enqueue(person2);

    assert(queue.size() == 2);
}
//checks size() and its accuracy with empty queue
void pq_sizeEmpty(){
    Passenger person1(1, 1, 2);
    PassengerQueue queue;

    queue.enqueue(person1);
    queue.dequeue();

    assert(queue.size() == 0);
}

//checks if the passengerQueue print function prints the accurate responce
void pq_print(){
    //initializes the test people & queue
    Passenger person1(1, 1, 2);
    Passenger person2(2, 0, 2);
    PassengerQueue queue;
    //adding to vector
    queue.enqueue(person1);
    queue.enqueue(person2);

    std::stringstream printCheck;
    queue.print(printCheck);
    assert(printCheck.str() == "[1, 1->2][2, 0->2]");
}