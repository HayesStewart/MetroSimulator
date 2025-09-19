/*
 *  PassengerQueue.cpp
 *  Hayes Stewart
 *  2/12/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * Creates the PassengerQueue Class and defines all data and functions 
 * initialized in PassengerQueue.h. Functions for queue manipulation 
 * such as Dequeue() & Enqeueu() are limited. Informing functions like size() 
 * and Print() return data and messages (quantitiy of passengers and the 
 * contents of the vector repsectivly). Most functiosn rely on provided Vector 
 * functions within the standard library.
 *
 */

#include <sstream>
#include <vector>
#include <iostream>
#include "PassengerQueue.h"

using namespace std;

/*
 * name:      front( )
 * purpose:   This returns the first passenger in the passengerQueue if present,
 *            if not calls runtime error 
 * arguments: none
 * returns:   The first passenger in passengerQueue
 * effects:   none
 */
Passenger PassengerQueue::front(){
    //checks if not empty, then returns passenger at index one
    if (queue.size() > 0){
        return queue[0];
    } else {
        //throws runtme error
        throw std::runtime_error("cannot return from empty Queue");
    }   
}

/*
 * name:      dequeue( )
 * purpose:   Removes the element at the front of the queue. throws error if 
 *            called on an empty queue 
 * arguments: none
 * returns:   none
 * effects:   removes first passenger in the queue
 */
void PassengerQueue::dequeue(){
    //checks if not empty, then removes passenger at index 0
    if (queue.size() > 0){
        queue.erase(queue.begin());
    } else {
        //throws runtime error
        throw std::runtime_error("cannot remove from empty Queue");
    }   
}

/*
 * name:      enqueue( )
 * purpose:   Inserts a new passenger at the end of the queue.
 * arguments: const passenger address
 * returns:   none
 * effects:   adds passenger to the back of the queue
 */
void PassengerQueue::enqueue(const Passenger &passenger){
    //vector function push_back to add to back
    queue.push_back(passenger);
}

/*
 * name:      size( )
 * purpose:   Returns the number of elements in the queue.
 * arguments: none
 * returns:   int representing quantitiy of passengers in the queue
 * effects:   none
 */
int PassengerQueue::size(){
    //vector function size to return size of queue
    return queue.size();
}

/*
 * name:      size( )
 * purpose:   Prints each Passenger in the PassengerQueue to the given output 
 *            stream from front to back, with no spaces in between and no 
 *            trailing newline.
 * arguments: address of output stream
 * returns:   none
 * effects:   prints out the contents of passenger queue
 */
void PassengerQueue::print(std::ostream &output){
    //goes through each passenger and calls the print passenger function
    for(int i = 0; i < queue.size(); i++){
        queue[i].print(output);
    }
}

