#pragma once
#include "prioqueue.h"
#include "readymissionsqueue.h"
#include "outmissions.h"
#include <iostream>
#include"linkedqueue.h"
#include"arraystack.h"
#include"linkedlist.h"
#include "missions.h"
#include"rovers.h"
#include"requests.h"
#include "UI.h"
using namespace std;
class marstation {
private:
	bool hasPendingWork() const;
	
	
	LinkedQueue<Mission*>  readypMissions;
	LinkedQueue<Mission*>  readydMissions;
	priQueue<Mission*>  executeMissions;
	ArrayStack<Mission*>  Missionsdone;
	LinkedQueue<NewRequest*>  Requests;
	

	LinkedQueue<Rover*> availablepRovers;
	LinkedQueue<Rover*> availablenRovers;
	LinkedQueue<Rover*> availabledRovers;
	LinkedQueue<Rover*> normalcheckupRovers, polarcheckupRovers, diggingcheckupRovers;
	UI ui;
	int n; 
	int currentDay;
public:
	priQueue<Mission*> backmissions;
	OUT_PriQueue outMissions;
	marstation();
	~marstation();
	readynormalmission ReadynMissions;
	LinkedQueue<Mission*>  AbortedMissions;
	bool loadinput( string filename);
	void HandleRequests(int currentDay);
	void PrintStatus(int currentDay);
	void MoveOutMissionsToExec(int currentDay);
	void MoveExecMissionsToBack(int currentDay);
	void MoveMissionsBackToDone(int currentDay);
	void MoveRoverFromCheckupToAvailable(int currentDay);
	void MoveRoverToAvailable(Rover *r);
	void InsertMission(Mission* m);
	void AddRover(Rover* r);
	void MoveRoverToCheckup(Rover*& rover);
	void MoveReadyToOut(int currentDay);
	void simulate(string filename);
	void abort(int missionID);
	void autoabort(int currentday);
	void MoveRovertoAvalaible_Checkup(Rover*);
	void saveOutput(const string& filename, int endDay);


};




