/*
 *  MetroSim.cpp
 *  Hayes Stewart
 *  2/20/2025
 *
 *  CS 15 HW 3 MetroSim 
 *
 * Creates and initializes functins and data for the MetroSim Class. Uses 
 * funtion runNexectute to control the program order and flow, organizing each 
 * step in the program, initializing vectors StationList and Onboard as well as 
 * other data. The Prompter function repetedly reads in either file or user 
 * prompted commands which trigger additional actions such as addPerson, 
 * MoveTrain, and Printer.
 *
 */

#include "MetroSim.h"
#include <sstream>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

/*
 * name:      runNexecute()
 * purpose:   This begins the simulation, initializes the station vector, 
 *            onboard vector, trainLocation, and checks the files given to 
 *            make sure they can be accessed. Then this function calls Prompter
 *            which opens the simulation up to actual command imputs. This 
 *            function also creates an istream which represents a command file 
 *            if given or cin if not given
 * arguments: Takes in all arguments given in terminal as a array of file names
 *            as well as an int that represents the number of arguments
 * returns:   none
 * effects:   starts the simulation, initializes variables and vectors, begins 
 *            prompter
 */
void MetroSim::runNexecute(int argc, char *argv[]){
    //checks file stations.txt, initializes StationList OnBoard& trainLocation
    ifstream instream;
    fileReader(instream, argv[1]);
    trainLocation = 0;
    runningId = 1;

    //checks if input is cin or a command file
    istream *inputStream; 
    ifstream inputFile;
        //checks for command file (4th argument)
        if(argc == 4){ 
            //tests if openable and sets it to 'inputStream'
            open_or_die(inputFile, argv[3]);
            inputStream = &inputFile;
        }else if(argc == 3){ 
            //otherwise inputStream is set to cin
            inputStream = &cin;
        }else {
            //if not enough arguments, calls error
            cerr << "ERROR: Expecting a data filename" << endl;
            exit(EXIT_FAILURE);
        }
    //creates instance of ostream, represents output file
    ofstream outStream;
    open_or_die(outStream, argv[2]);

    //executes program and collects input
    prompter(outStream, inputStream);
    if(argc == 4){ 
        inputFile.close();
    }
}

/*
 * name:      Open_or_die()
 * purpose:   Checks if a file is able to be opened and used. Sets provided 
 *            stream to the file described by 'file_name'. If file unopenable, 
 *            quits program
 * arguments: Takes in an empty instance of a stream and a file_name
 * effects:   gives a stream value of the file provided, and checks if file 
 *            is usable
 */

template<typename streamType>   
void MetroSim::open_or_die(streamType &stream, char *file_name){ 
    //opens stream file with given name
    stream.open(file_name);
    if (not stream.is_open()) {
        //calls error if unopenable, exits 
        cerr << "Unable to open: " << file_name << endl;
        exit(EXIT_FAILURE);
    }
}

/*
 * name:      fileReader()
 * purpose:   Reads the station file provided line by line and initializes both 
 *            the stationList and onBoard vectors with the stations
 * arguments: Takes in a char file_name, represents stationList, this is char
 *            held in the argv array at index one. 
 * effects:   initializes and populates the stationList and onboard vectors 
 *            with data provided in station.txt
 */
void MetroSim::fileReader(ifstream& stream, char *filename){
    //tries to open station file, checks if possible
    open_or_die(stream, filename);

    //reads out each line one at a time, adds to stationList
    string current_line;
    while(getline(stream, current_line)){
        //creates instances of and initializes the stations
        Stations stop;
        stop.name = current_line;
        stop.ifTrain = false;

        stationList.push_back(stop);
        
        //creates respective spot in onBoard
        PassengerQueue empty;
        onBoard.push_back(empty);
    }
    //setting the train to 0 at the beginning
    stationList[0].ifTrain = true;
    stream.close();
}

/*
 * name:      Prompter()
 * purpose:   depending on imput, Repetedly prompts the user to enter commands 
 *            or reads each command from the command.txt file. Triggers 
 *            responses to commands such as move, addPerson, and quit
 * arguments: Takes in a output stream and input stream
 * effects:   runs the continuous loop that brings commands to the sim through
 *            input
 */
void MetroSim::prompter(ofstream& outPut, istream *input){
    printer();
    bool running = true;
    string queryType;
    while(running){
        //prompts for command and takes in response 
        cout << "Command? ";
        *input >> queryType;
        //if p called - uses addPerson 
        if (queryType == "p"){
            int start = 0;
            int end = 0;
            *input >> start >> end;
            addPerson(start, end);
        //m commands
        } else if (queryType == "m"){
            //takes in the second letter
            string mType;
            *input >> mType;
            //inputStream >> queryType;
            if(mType == "m"){ 
                //moves train
                moveTrain(outPut);                                       
            } else if (mType == "f"){ 
                cout << "Thanks for playing MetroSim. Have a nice day!" 
                    << endl;
                running = false;
                break;
            }
        }
        printer();
    }
    outPut.close();
}


/*
 * name:      MoveTrain()
 * purpose:   moves train up one station. runs all appropriate steps after such
 *            as checking for waiting people, moving passengers around, dropping
 *            passengers off. Prints all passenger drop offs to output file,
 *            prints sim to the terminal
 * arguments: Takes in a output stream
 * effects:   Moves the train to the next station, changes passengers possitions
 *            if nessisary
 */
void MetroSim::moveTrain(ofstream& outPut){
    while(stationList[trainLocation].waiting.size() > 0){
        Passenger temp = stationList[trainLocation].waiting.front();
        //add passenger to onBoard slot of their destination
        onBoard[temp.getEndingStation()].enqueue(temp);
        stationList[trainLocation].waiting.dequeue();
    }

    //if its at the last station, goes back to 0
    int vecSize = static_cast<int>(stationList.size());
    if (trainLocation == (vecSize - 1)){
        //updates the ifTrain bool
        stationList[trainLocation].ifTrain = false;
        stationList[0].ifTrain = true;
        trainLocation = 0;
    }else{
        //location increased, station bools updated
        stationList[trainLocation].ifTrain = false;
        stationList[trainLocation + 1].ifTrain = true;
        trainLocation += 1;
    }

    while(onBoard[trainLocation].size() > 0){
        //grab first person, 
        Passenger temp = onBoard[trainLocation].front();
        outPut << "Passenger " << temp.getId() << " left train at station " <<
                stationList[temp.getEndingStation()].name << endl;
        //removes from onboard
        onBoard[trainLocation].dequeue();
    }
}

/*
 * name:      addPerson()
 * purpose:   Adds a passenger to one of the waiting PassengerQueues within the 
 *            station list. 
 * arguments: Takes in int start - representing station to be added to, and 
 *            int end, where the desination is
 * effects:   adds passenger to a waiting passengerQueue
 */
void MetroSim::addPerson(int start, int end){
    //check if there is anyone else at the passenger queue 
    int id = runningId;
    //create a new instance of a person and adds to station
    Passenger temp = Passenger(id, start, end); 
    stationList[start].waiting.enqueue(temp); 
    //updates id number
    runningId++;
}


/*
 * name:      Printer()
 * purpose:   Prints the simulation out to the terminal with updates after 
 *            each command
 * arguments: output stream
 * effects:   prints sim layout to the terminal
 */
void MetroSim::printer(){
    cout << "Passengers on the train: {";
        //prints out all passengers in onBoard 
    int vecSize = static_cast<int>(onBoard.size());
        for(int i = 0; i < vecSize; i++){
            if (onBoard[i].size() > 0){ onBoard[i].print(cout); }                               
        }
    cout << "}" << endl;
    //repeats accross all stations, checks if train is present
    for(int i = 0; i < vecSize; i++){
        if(stationList[i].ifTrain){ cout << "TRAIN: "; }
        else { cout << "       "; }
        //prints station info
        cout << "[" << i << "] " << stationList[i].name << " {";
        //prints waiting 
        stationList[i].waiting.print(cout);
        cout << "}" << endl;
    }
}