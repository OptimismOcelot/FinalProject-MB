//
// Created by William Wright on 10/28/26.
//

//Un-altered (Same)
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

#include "Location.h"
#include "Mission.h"
#include "ErrorText.h"

/*
Mission::Mission(string theCommands) {
    commands = theCommands;
}
*/

Mission::Mission(){}
Mission::Mission(const string& filename){
    ifstream file(filename);
    if (!file) {
        cerr << RED << "Could not open " << filename << RESET << endl;
        cout << "Ending Program...";
        exit(1);
    }
    string lines;
    
    int count = 0;
    
    
    
    // ofstream clearFile("ValidMissions.txt", ios::trunc);
    // clearFile.close();
    while (getline(file,lines)) {
        /*
        bool validLine = false;
        istringstream line(lines);
        char holder;
        ofstream ToFile("ValidMissions.txt", ios::app);
        if (!ToFile) {
            cerr << RED << "Could not create file." << RESET; 
            exit(1);
        }
        while (line >> holder) {
            if (holder == '#') break; // skip rest of line if '#' comes in between mission commands
            else validLine = true;
            ToFile << holder;
            
        }
        if (validLine) {
            count++;
            ToFile << endl;
        }    
        ToFile.close();
        */
        bool validLine = false;
        istringstream line(lines);
        char command;
        //vector<char> missionLine;
        string missionLine;
        while (line >> command) {
            if (command == '#') break; // skip rest of line if '#' comes in between mission commands
            else {
                validLine = true;
                missionLine.push_back(command);
            }
            
        }
        Mission::missions.push_back(missionLine);
        if (validLine) {
            count++;
        }
    }

    if (count == 0) {
        cerr << RED << filename << " has no valid missions" << RESET << endl; 
        cout << "Ending program...";
        exit(1);
    }
    cout << "Missions loaded: " << count;
}

bool Mission::isQuit() {
    return commands == "quit";
}

string Mission::getStatus() {
    string status = "-----Mission Complete!-----\n";
    status += "Number of Successful Commands: " + to_string(numSuccessfulCommands) + "\n";
    if (goalReached) {
        status += "Goal reached!\n";
    }
    return status;
}

string Mission::getCommands() {
    return commands;
}


Location &Mission::getGoal() {
    return goal;
}

void Mission::setGoal(Location& newGoal) {
    goal = newGoal;
}

void Mission::setGoalReached(bool successOrFailure) {
    goalReached = successOrFailure;
}

void Mission::incrementSuccessfulCommandCount() {
    numSuccessfulCommands++;
}
