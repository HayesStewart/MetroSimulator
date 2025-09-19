/*
 *  passenger.h
 *  Hayes Stewart
 *  2/12/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * 
 * Creates the Passenger Class and declairs which data and functions are 
 * to be public or private. Initializes all data and functions related to the
 * Passenger and defined in Passenger.cpp. The constructor requires
 * initialization to fill passenger with all private variables. Public getter
 * functions return private variables, the print function sends a string 
 * message containing the passengers to the output file provided. 
 *
 */

#ifndef __PASSENGER_H__
#define __PASSENGER_H__

#include <iostream>

class Passenger {
   public:
    Passenger(int id, int startingStation, int endingStation);
    int getId();
    int getStartingStation();
    int getEndingStation();
    void print(std::ostream &output);

   private:
    int id;
    int startingStation;
    int endingStation;
};

#endif

