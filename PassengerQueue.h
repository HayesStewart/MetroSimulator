/*
 *  passengerQueue.h
 *  Hayes Stewart
 *  2/12/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * 
 * Creates the PassengerQueue Class and declairs which data and functions are 
 * to be public or private. Initializes all data and functions related to the
 * PassengerQueue, later defined in Passenger.cpp - this includes basic vector 
 * manipiulation functions such as Dequeue() & Enqeueu(), as well as size() and 
 * Print() which return the quantitiy of passengers and the contents of the 
 * vector repsectivly. Contains Vecter Queue, which is the data type of the 
 * queue and does the heavy lifting. Most functiosn rely on provided Vector 
 * functions within the standard library.
 *
 */

#ifndef __PASSENGERQUEUE_H__
#define __PASSENGERQUEUE_H__

#include <iostream>
#include <vector>
#include "Passenger.h"

using namespace std;


class PassengerQueue {
    public:     
        Passenger front();
        void dequeue();
        void enqueue(const Passenger &passenger);
        int size();
        void print(std::ostream &output);

    private:
        vector<Passenger> queue;


};

#endif


