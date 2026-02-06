#include "missions.h"
#include"rovers.h"
Mission::Mission(int ID, char TYP, int RDAY, int TLOC, int DUR)
{
    id = ID;
    type = TYP;
    readyDay = RDAY;
    targetLocation = TLOC;
    duration = DUR;
    launchDay = 0;
    finishDay = 0;
    waitingDays = 0;
    turnaroundDays = 0;
    isoutaborted = false;  // CRITICAL: Initialize this!
    assignedRover = nullptr;
    state = 'R';
}

int Mission::getID() const {
    return id;
}

char Mission::getType() const {
    return type;
}

int Mission::getReadyDay() const {
    return readyDay;
}

int Mission::getTargetLocation() const {
    return targetLocation;
}

int Mission::getDuration() const {
    return duration;
}

int Mission::getLaunchDay() const {
    return launchDay;
}

int Mission::getFinishDay() const {
    return finishDay;
}

int Mission::getWaitingDays() const {
    return waitingDays;
}

int Mission::getTurnaroundDays() const {
    return turnaroundDays;
}

Rover* Mission::getAssignedRover() const {
    return assignedRover;
}

char Mission::getState() const {
    return state;
}

void Mission::incrementwaitingdays()
{
	waitingDays++;
}


void Mission::setLaunchDay(int day) {
    launchDay = day;
   
}

void Mission::setFinishDay(int day) {
    finishDay = day;
    
}

void Mission::setAssignedRover(Rover* rover) {
    assignedRover = rover;
}

void Mission::setState(char newState) 
{
    
    state = newState;
}

void Mission::incrementWaitingDays()
{
	waitingDays++;
}

void Mission::calculateWaitingDays() {
    if (launchDay > 0) {
        int computed = launchDay - readyDay;
        // Preserve any per-day increments that may already be stored.
        if (computed > waitingDays) waitingDays = computed;
    }
}

void Mission::calculateTurnaroundDays() {
    if (finishDay > 0) {
        turnaroundDays = finishDay - readyDay;
    }
}

void Mission::setisoutaborted(bool s)
{
    isoutaborted = s;
}
bool Mission::getisoutaborted()
{
    return isoutaborted;
}
string Mission::getTypeString() const {
    string typeStr = "";
    typeStr += type;  
    return typeStr;
}

string Mission::getStateString() const {
    switch (state) {
    case 'R':
        return "RDY";
    case 'O':
        return "OUT";
    case 'E':
        return "EXEC";
    case 'B':
        return "BACK";
    case 'D':
        return "DONE";
    default:
        return "UNKNOWN";
    }
}

bool Mission::isReady(int currentDay) const {
    return (readyDay <= currentDay);
}

ostream& operator<<(ostream& out, const Mission* m) {

    if (m) 
    {
        if (m->getAssignedRover() == nullptr)
        {
            out << m->getID()
                << ",";
        }
        else
        {
            out << "[" << m->getID() << "/" << m->getAssignedRover()->getid() << "]";
        }
        
    }
    return out;
}


