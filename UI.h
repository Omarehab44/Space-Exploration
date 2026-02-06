#pragma once // Ensure this is at the top
#include <iostream>
#include <string>
#include "prioqueue.h"
#include "readymissionsqueue.h"
#include "outmissions.h"
#include "linkedqueue.h"
#include "arraystack.h"
#include "linkedlist.h"
#include "missions.h"
#include "rovers.h"
#include "requests.h"

using namespace std;

class UI {
public:
    UI() = default;

    // --- NEW FUNCTIONS START ---

    // Asks user for Mode (1 = Interactive, 2 = Silent)
    int getMode();

    // Prints the start message for Silent Mode
    void printSilentStart();

    // Prints the end message for Silent Mode
    void printSilentEnd();

    // Pauses the screen until user presses Enter (for Interactive Mode)
    void Wait();

    // --- NEW FUNCTIONS END ---

    void GetFileNames(string& inputFile);

    void PrintStatus(
        int currentDay,
        OUT_PriQueue& outMissions,
        readynormalmission& ReadynMissions,
        LinkedQueue<Mission*>& readypMissions,
        LinkedQueue<Mission*>& readydMissions,
        priQueue<Mission*>& executeMissions,
        ArrayStack<Mission*>& Missionsdone,
        LinkedQueue<NewRequest*>& Requests,
        LinkedQueue<Mission*>& AbortedMissions,
        priQueue<Mission*>& backmissions,
        LinkedQueue<Rover*>& availablepRovers,
        LinkedQueue<Rover*>& availablenRovers,
        LinkedQueue<Rover*>& availabledRovers,
        LinkedQueue<Rover*>& normalcheckupRovers,
        LinkedQueue<Rover*>& polarcheckupRovers,
        LinkedQueue<Rover*>& diggingcheckupRovers
    );
};