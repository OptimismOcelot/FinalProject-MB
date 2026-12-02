//
// Created by William Wright on 10/28/26.
//

#ifndef CSCI1300_CS1_MISSION_H
#define CSCI1300_CS1_MISSION_H

#include <string> // added
#include "Location.h" // added
using namespace std; // added

//~~~Minimal changes -- Possibly no change required~~~~~~~~~
class Mission {
    Location goal;
    string commands;
    bool goalReached = false;
    int numSuccessfulCommands = 0;

public:
    Mission(); // Added
    //Mission(string theCommands);
    Mission(const string& filename);

    bool isQuit();
    string getStatus();
    string getCommands();
    Location& getGoal();
    void setGoal(Location& newGoal);
    void setGoalReached(bool successOrFailure);
    void incrementSuccessfulCommandCount();
};

#endif //CSCI1300_CS1_MISSION_H
