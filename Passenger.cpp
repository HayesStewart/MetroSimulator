/*
 *  Passenger.cpp
 *  Hayes Stewart
 *  2/12/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * 
 * Creates the Passenger Class, defining all data and functions relevent.  
 * The constructor requires initialization to fill passenger with all private 
 * variables. Public getter functions such as getID, getStartingStation, and 
 * getEndingStation return private variables so they can be used in other files 
 * such as PassengerQUeue and MetroSim. The print function sends a string 
 * message containing the passengers to the output file provided. 
 *
 */

#include "Passenger.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

/*
 * name:      Passenger( )
 * purpose:   This is the constructor for Passenger that initializes
 *            a Passenger object with an ID, starting station, and 
 *            ending station.
 * arguments: An integer passenger ID, an integer starting station,
 *            and an integer ending station. 
 * returns:   none
 * effects:   Constructs a Passenger with the provided information.
 * note:      Students do not have to modify this function.
 */
Passenger::Passenger(int id, int startingStation, int endingStation) {
    this->id = id;
    this->startingStation = startingStation;
    this->endingStation = endingStation;
}

/*
 * name:      getId( )
 * purpose:   This is the getter (aka accessor) function that provides
 *            access to the Passenger's ID. 
 * arguments: none
 * returns:   The Passenger's ID. 
 * effects:   none
 * note:      Students do not have to modify this function.
 */
int Passenger::getId() { return id; }

/*
 * name:      getStartingStation( )
 * purpose:   This is the getter (aka accessor) function that provides
 *            access to the Passenger's starting station. 
 * arguments: none
 * returns:   The Passenger's starting station. 
 * effects:   none
 * note:      Students do not have to modify this function.
 */
int Passenger::getStartingStation() { return startingStation; }

/*
 * name:      getEndingStation( )
 * purpose:   This is the getter (aka accessor) function that provides
 *            access to the Passenger's ending station. 
 * arguments: none
 * returns:   The Passenger's ending station. 
 * effects:   none
 * note:      Students do not have to modify this function.
 */
int Passenger::getEndingStation() { return endingStation; }

/*
 * name:      print()
 * purpose:   This displays a passengers contents by sending it to output 
 * arguments: ostream &output, this is the file that the passenger info will be
 *            sent to.
 * returns:   none
 * effects:   Prints/sends out output
 */
void Passenger::print(std::ostream &output) {
    output << "[" << id << ", " 
            << startingStation << "->" 
            << endingStation << "]";
}
