/*
 *  MetroSim.h
 *  Hayes Stewart
 *  2/20/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * Defines functins and data for the MetroSim Class. The only public function 
 * is the runNexecute, this allows the user to only begin the simulation, 
 * providing them only the ability to imput commands. 
 * The only struct used is the Station struct inorder to effectivly organize 
 * data in the stationList.
 *
 */

#ifndef _METROSIM_H_
#define _METROSIM_H_
#include <iostream>
#include <fstream>
#include <istream>
#include <string>
#include <vector>
#include "PassengerQueue.h"
#include "Passenger.h"

using namespace std;

class MetroSim
{
public:
    void runNexecute(int argc, char *argv[]); 
    
private:
    //functions
    template<typename streamType>   
    void open_or_die(streamType &stream, char *file_name);
    void prompter(ofstream& outPut, istream *inputStream);
    void moveTrain(ofstream& outPut);
    void fileReader(ifstream& stream, char *filename);
    void printer();
    void addPerson(int start, int end); 
    
    //structs
    struct Stations{
        string name;
        PassengerQueue waiting;
        bool ifTrain;
    };

    //data
    int trainLocation;
    int runningId;
    vector<PassengerQueue> onBoard;
    vector<Stations> stationList;
    
};

#endif
