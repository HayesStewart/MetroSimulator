/*
 *  Main.cpp
 *  Hayes Stewart
 *  2/20/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * Main creates an instance of the MetroSim class and calls the metroSim 
 * function runNexecute. This creates begins the simulation, the rest is 
 * controlled by the metroSim functions.
 *
 */

#include <iostream>
#include <fstream>
#include <string>
#include "MetroSim.h"

using namespace std;

/*
 * name:      Main()
 * purpose:   This begins the simulation by creating an instance of metro sim 
 *            and running the function run and exicute
 * arguments: Takes in all arguments given in terminal as a array of file names
 *            as well as an int that represents the number of arguments
 * returns:   none
 * effects:   starts the simulation by calling runNexecute
 */
int main(int argc, char *argv[]){
        //create a new instance of the metroSim Class
        MetroSim mySim;
        //calls function Run and Execute on mySim
        mySim.runNexecute(argc, argv);
        return 0;
}


