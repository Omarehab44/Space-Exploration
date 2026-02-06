//#include "missions.h"
#include "requests.h"
#include "Marstation.h"
#include <fstream>
#include <sstream>
#include <limits>
#include <iostream>
#include <vector>
#include<algorithm>
#include <iomanip>

bool marstation::hasPendingWork() const {
    return !Requests.isEmpty()
        || !ReadynMissions.isEmpty()
        || !readypMissions.isEmpty()
        || !readydMissions.isEmpty()
        || !outMissions.isEmpty()
        || !executeMissions.isEmpty()
        || !backmissions.isEmpty();
}

void marstation::InsertMission(Mission* m)
{
    if (!m) return;
    char t = m->getType();
    if (t == 'N' || t == 'n') {
        ReadynMissions.enqueue(m);
    }
    else if (t == 'P' || t == 'p') {
        readypMissions.enqueue(m);
    }
    else if (t == 'D' || t == 'd') {
        readydMissions.enqueue(m);
    }
}

void marstation::HandleRequests(int currentDay)
{
    NewRequest* req = nullptr;

    while (!Requests.isEmpty())
    {
        if (Requests.peek(req) && req->getRequestDay() == currentDay) {
            Requests.dequeue(req);
            req->Operate(this);
            delete req;
        }
        else {
            break;
        }
    }
}

marstation::marstation()
{
}

bool marstation::loadinput(string filename) {
    ifstream file(filename);
    if (!file)
    {
        cout << "Error cannot open file " << filename << endl;
        return false;
    }

    int dr, pr, nr;
    file >> dr >> pr >> nr;
    int drspeed, prspeed, nrspeed;
    file >> drspeed >> prspeed >> nrspeed;
    int numofmissionsbeforecheckups, drcd, prcd, nrcd;
    file >> numofmissionsbeforecheckups >> drcd >> prcd >> nrcd;

    for (int i = 0; i < dr; i++)
    {
        Rover* rover = new Rover(i + 1, 'D', drspeed, drcd, numofmissionsbeforecheckups);
        AddRover(rover);
    }
    for (int i = 0; i < pr; i++)
    {
        Rover* rover = new Rover(i + 1, 'P', prspeed, prcd, numofmissionsbeforecheckups);
        AddRover(rover);
    }
    for (int i = 0; i < nr; i++)
    {
        Rover* rover = new Rover(i + 1, 'N', nrspeed, nrcd, numofmissionsbeforecheckups);
        AddRover(rover);
    }

    int numberofrequests;
    file >> numberofrequests;
    n = numberofrequests;
    char x;
    char ty;
    int readyday;
    int id;
    int targetloc;
    int duration;

    for (int i = 0; i < numberofrequests; i++)
    {
        file >> x;
        if (x == 'R')
        {
            file >> ty >> readyday >> id >> targetloc >> duration;
            NewRequest* mission = new NewRequest(readyday, id, ty, targetloc, duration);
            Requests.enqueue(mission);
        }
    }

    return true;
}

void marstation::PrintStatus(int currentDay)
{
    ui.PrintStatus(currentDay,
        outMissions,
        ReadynMissions,
        readypMissions,
        readydMissions,
        executeMissions,
        Missionsdone,
        Requests,
        AbortedMissions,
        backmissions,
        availablepRovers,
        availablenRovers,
        availabledRovers,
        normalcheckupRovers,
        polarcheckupRovers,
        diggingcheckupRovers);
}

void marstation::AddRover(Rover* rover)
{
    if (rover->gettype() == 'N') {
        availablenRovers.enqueue(rover);
    }
    if (rover->gettype() == 'D') {
        availabledRovers.enqueue(rover);
    }
    if (rover->gettype() == 'P') {
        availablepRovers.enqueue(rover);
    }
}


void marstation::MoveRoverToCheckup(Rover*& rover)
{
    if (!rover) return;

    rover->setavailable(false);

    if (rover->gettype() == 'N')
        normalcheckupRovers.enqueue(rover);
    else if (rover->gettype() == 'D')
        diggingcheckupRovers.enqueue(rover);
    else if (rover->gettype() == 'P')
        polarcheckupRovers.enqueue(rover);
}

void marstation::MoveRoverToAvailable(Rover* r)
{
    if (!r) return;

    if (r->gettype() == 'N')
        availablenRovers.enqueue(r);
    else if (r->gettype() == 'D')
        availabledRovers.enqueue(r);
    else if (r->gettype() == 'P')
        availablepRovers.enqueue(r);
}

void marstation::MoveRovertoAvalaible_Checkup(Rover* rover)
{
    if (!rover) return;

    if (rover->needscheckup())
    {
        rover->startcheckup(currentDay);
        MoveRoverToCheckup(rover);
    }
    else
    {
        rover->setavailable(true);
        MoveRoverToAvailable(rover);
    }
}

void marstation::MoveRoverFromCheckupToAvailable(int currentDay)
{
    Rover* rover;

    // Normal Rovers
    int count = normalcheckupRovers.getcount();
    for (int i = 0; i < count; i++)
    {
        normalcheckupRovers.dequeue(rover);
        if (rover && rover->getavailableday() <= currentDay)
        {
            rover->resetmissionscompleted();
            rover->setavailable(true);
            availablenRovers.enqueue(rover);
        }
        else if (rover)
        {
            normalcheckupRovers.enqueue(rover);
        }
    }

    // Polar Rovers
    count = polarcheckupRovers.getcount();
    for (int i = 0; i < count; i++)
    {
        polarcheckupRovers.dequeue(rover);
        if (rover && rover->getavailableday() <= currentDay)
        {
            rover->resetmissionscompleted();
            rover->setavailable(true);
            availablepRovers.enqueue(rover);
        }
        else if (rover)
        {
            polarcheckupRovers.enqueue(rover);
        }
    }

    // Digging Rovers
    count = diggingcheckupRovers.getcount();
    for (int i = 0; i < count; i++)
    {
        diggingcheckupRovers.dequeue(rover);
        if (rover && rover->getavailableday() <= currentDay)
        {
            rover->resetmissionscompleted();
            rover->setavailable(true);
            availabledRovers.enqueue(rover);
        }
        else if (rover)
        {
            diggingcheckupRovers.enqueue(rover);
        }
    }
}

void marstation::MoveMissionsBackToDone(int currentDay)
{
    Mission* temp;
    int x;

    while (backmissions.peek(temp, x))
    {
        int actualArrivalDay = -x;

        if (actualArrivalDay == currentDay)
        {
            backmissions.dequeue(temp, x);
            temp->calculateTurnaroundDays();
            temp->setState('D');

            Rover* rover = temp->getAssignedRover();

            if (temp->getisoutaborted())
            {
                AbortedMissions.enqueue(temp);
            }
            else
            {
                Missionsdone.push(temp);
            }

            if (rover)
            {
                rover->removeassignedmission();
                rover->incrementmissionscompleted();
                MoveRovertoAvalaible_Checkup(rover);
            }
        }
        else
        {
            break;
        }
    }
}


void marstation::MoveReadyToOut(int currentDay)
{
    Mission* temp = nullptr;
    Rover* rover = nullptr;

    // Polar Missions
    while (!readypMissions.isEmpty())
    {
        readypMissions.peek(temp);

        if (temp && temp->getReadyDay() <= currentDay)
        {
            rover = nullptr;

            if (!availablepRovers.isEmpty())
            {
                availablepRovers.dequeue(rover);
            }
            else if (!availablenRovers.isEmpty())
            {
                availablenRovers.dequeue(rover);
            }
            else if (!availabledRovers.isEmpty())
            {
                availabledRovers.dequeue(rover);
            }

            if (rover)
            {
                readypMissions.dequeue(temp);
                temp->setAssignedRover(rover);
                rover->assignmission(temp);
                temp->setLaunchDay(currentDay);
                temp->calculateWaitingDays();
                temp->setState('O');
                int travelDays = rover->calctraveldays(temp->getTargetLocation());
                int arrivalDay = currentDay + travelDays;
                outMissions.enqueue(temp, -arrivalDay);
            }
            else
            {
                temp->incrementWaitingDays();
                break;
            }
        }
        else
        {
            break;
        }
    }

    // Normal Missions
    Mission* temp2 = nullptr;
    while (!ReadynMissions.isEmpty())
    {
        ReadynMissions.peek(temp2);

        if (temp2 && temp2->getReadyDay() <= currentDay)
        {
            rover = nullptr;

            if (!availablenRovers.isEmpty())
            {
                availablenRovers.dequeue(rover);
            }
            else if (!availablepRovers.isEmpty())
            {
                availablepRovers.dequeue(rover);
            }

            if (rover)
            {
                ReadynMissions.dequeue(temp2);
                temp2->setAssignedRover(rover);
                rover->assignmission(temp2);
                temp2->setLaunchDay(currentDay);
                temp2->calculateWaitingDays();
                temp2->setState('O');
                int travelDays = rover->calctraveldays(temp2->getTargetLocation());
                int arrivalDay = currentDay + travelDays;
                outMissions.enqueue(temp2, -arrivalDay);
            }
            else
            {
                temp2->incrementwaitingdays();
                break;
            }
        }
        else
        {
            break;
        }
    }

    // Digging Missions
    Mission* temp3 = nullptr;
    while (!readydMissions.isEmpty())
    {
        readydMissions.peek(temp3);

        if (temp3 && temp3->getReadyDay() <= currentDay)
        {
            rover = nullptr;

            if (!availabledRovers.isEmpty())
            {
                availabledRovers.dequeue(rover);
            }
            else if (!availablenRovers.isEmpty())
            {
                availablenRovers.dequeue(rover);
            }
            else if (!availablepRovers.isEmpty())
            {
                availablepRovers.dequeue(rover);
            }

            if (rover)
            {
                readydMissions.dequeue(temp3);
                temp3->setAssignedRover(rover);
                rover->assignmission(temp3);
                temp3->setLaunchDay(currentDay);
                temp3->calculateWaitingDays();
                temp3->setState('O');
                int travelDays = rover->calctraveldays(temp3->getTargetLocation());
                int arrivalDay = currentDay + travelDays;
                outMissions.enqueue(temp3, -arrivalDay);
            }
            else
            {
                temp3->incrementwaitingdays();
                break;
            }
        }
        else
        {
            break;
        }
    }
}

void marstation::MoveOutMissionsToExec(int currentDay)
{
    Mission* mission;
    int x;

    while (outMissions.peek(mission, x))
    {
        if (!mission) {
            break;
        }

        Rover* rover = mission->getAssignedRover();
        if (!rover) {
            break;
        }

        int arrivalDay = -x;

        if (arrivalDay == currentDay)
        {
            outMissions.dequeue(mission, x);
            int finishDay = currentDay + mission->getDuration();
            executeMissions.enqueue(mission, -finishDay);
            mission->setState('E');
        }
        else
        {
            break;
        }
    }
}

void marstation::MoveExecMissionsToBack(int currentDay)
{
    Mission* m;
    int finishDay;

    while (executeMissions.peek(m, finishDay))
    {
        int actualFinishDay = -finishDay;

        if (actualFinishDay == currentDay)
        {
            executeMissions.dequeue(m, finishDay);
            m->setFinishDay(currentDay);

            Rover* r = m->getAssignedRover();
            int travelDays = r->calctraveldays(m->getTargetLocation());
            int returnDay = currentDay + travelDays;

            backmissions.enqueue(m, -returnDay);
            m->setState('B');
        }
        else
        {
            break;
        }
    }
}

void marstation::simulate(string filename)
{
    UI ui;
    int mode = ui.getMode();

    if (mode == 2) ui.printSilentStart();

    loadinput(filename);
    currentDay = 1;

    while (!ReadynMissions.isEmpty() || !readypMissions.isEmpty() || !readydMissions.isEmpty() ||
        !outMissions.isEmpty() || !executeMissions.isEmpty() || !backmissions.isEmpty() ||
        !Requests.isEmpty() || !diggingcheckupRovers.isEmpty() || !normalcheckupRovers.isEmpty() ||
        !polarcheckupRovers.isEmpty())
    {
        HandleRequests(currentDay);
        autoabort(currentDay);
        MoveRoverFromCheckupToAvailable(currentDay);
        MoveMissionsBackToDone(currentDay);
        MoveExecMissionsToBack(currentDay);
        MoveOutMissionsToExec(currentDay);
        MoveReadyToOut(currentDay);
        abort(103);

        if (mode == 1)
        {
            ui.PrintStatus(
                currentDay, outMissions, ReadynMissions, readypMissions, readydMissions,
                executeMissions, Missionsdone, Requests, AbortedMissions, backmissions,
                availablepRovers, availablenRovers, availabledRovers,
                normalcheckupRovers, polarcheckupRovers, diggingcheckupRovers
            );
            ui.Wait();
        }
        currentDay++;
    }
	saveOutput("output.txt", currentDay - 1);   

    if (mode == 2) ui.printSilentEnd();
    else cout << "Simulation Ends. Output file created." << endl;
}

void marstation::abort(int missionID)
{
    Mission* temp;
    readynormalmission tempready;
    OUT_PriQueue tempout;
    bool foundInReady = false;
    bool foundInOut = false;

    while (!ReadynMissions.isEmpty())
    {
        ReadynMissions.dequeue(temp);
        tempready.enqueue(temp);
        if (temp->getID() == missionID)
        {
            foundInReady = true;
        }
    }

    while (!tempready.isEmpty())
    {
        tempready.dequeue(temp);
        ReadynMissions.enqueue(temp);
    }

    if (foundInReady)
    {
        ReadynMissions.abortmissions(missionID, this);
        return;
    }

    while (!outMissions.isEmpty())
    {
        int pri;
        outMissions.dequeue(temp, pri);
        tempout.enqueue(temp, pri);
        if (temp->getID() == missionID)
        {
            foundInOut = true;
        }
    }

    while (!tempout.isEmpty())
    {
        int pri;
        tempout.dequeue(temp, pri);
        outMissions.enqueue(temp, pri);
    }

    if (foundInOut)
    {
        outMissions.AbortoutMission(missionID, this);
    }
}

void marstation::autoabort(int currentDay)
{
    Mission* temp;
    LinkedQueue<Mission*> temppolar;

    while (!readypMissions.isEmpty())
    {
        readypMissions.dequeue(temp);
        int waitingDays = currentDay - temp->getReadyDay();

        if (waitingDays > (2 * temp->getDuration()))
        {
            AbortedMissions.enqueue(temp);
        }
        else
        {
            temppolar.enqueue(temp);
        }
    }

    while (!temppolar.isEmpty())
    {
        temppolar.dequeue(temp);
        readypMissions.enqueue(temp);
    }
}

marstation::~marstation()
{
    Mission* m;
    int pri;

    while (!ReadynMissions.isEmpty()) {
        ReadynMissions.dequeue(m);
        delete m;
    }
    while (!readypMissions.isEmpty()) {
        readypMissions.dequeue(m);
        delete m;
    }
    while (!readydMissions.isEmpty()) {
        readydMissions.dequeue(m);
        delete m;
    }
    while (!outMissions.isEmpty()) {
        outMissions.dequeue(m, pri);
        delete m;
    }
    while (!executeMissions.isEmpty()) {
        executeMissions.dequeue(m, pri);
        delete m;
    }
    while (!backmissions.isEmpty()) {
        backmissions.dequeue(m, pri);
        delete m;
    }
    while (!Missionsdone.isEmpty()) {
        Missionsdone.pop(m);
        delete m;
    }
    while (!AbortedMissions.isEmpty()) {
        AbortedMissions.dequeue(m);
        delete m;
    }

    Rover* r;
    while (!availablenRovers.isEmpty()) {
        availablenRovers.dequeue(r);
        delete r;
    }
    while (!availablepRovers.isEmpty()) {
        availablepRovers.dequeue(r);
        delete r;
    }
    while (!availabledRovers.isEmpty()) {
        availabledRovers.dequeue(r);
        delete r;
    }
    while (!normalcheckupRovers.isEmpty()) {
        normalcheckupRovers.dequeue(r);
        delete r;
    }
    while (!polarcheckupRovers.isEmpty()) {
        polarcheckupRovers.dequeue(r);
        delete r;
    }
    while (!diggingcheckupRovers.isEmpty()) {
        diggingcheckupRovers.dequeue(r);
        delete r;
    }
}
void marstation::saveOutput(const string& filename, int endDay)
{
    std::ofstream out(filename);
    if (!out) {
        std::cout << "Error: cannot open output file " << filename << std::endl;
        return;
    }

    // Collect DONE missions without losing them (restore after reading)
    std::vector<Mission*> doneList;
    Mission* m = nullptr;
    ArrayStack<Mission*> tmpStack;
    while (Missionsdone.pop(m)) {
        doneList.push_back(m);
        tmpStack.push(m);
    }
    // restore Missionsdone
    while (tmpStack.pop(m)) {
        Missionsdone.push(m);
    }

    // Collect Aborted missions without losing them (restore after reading)
    std::vector<Mission*> abortedList;
    LinkedQueue<Mission*> tmpQ;
    while (!AbortedMissions.isEmpty()) {
        Mission* a = nullptr;
        AbortedMissions.dequeue(a);
        abortedList.push_back(a);
        tmpQ.enqueue(a);
    }
    while (!tmpQ.isEmpty()) {
        Mission* a = nullptr;
        tmpQ.dequeue(a);
        AbortedMissions.enqueue(a);
    }

    // Sort DONE missions by finish day (Fday) descending
    std::sort(doneList.begin(), doneList.end(), [](Mission* A, Mission* B) {
        return A->getFinishDay() > B->getFinishDay();
        });

    // Output lines: Fday ID Rday Wdays MDUR Tdays (one line per DONE mission)
    for (Mission* mm : doneList) {
        out << mm->getFinishDay() << " "
            << mm->getID() << " "
            << mm->getReadyDay() << " "
            << mm->getWaitingDays() << " "
            << mm->getDuration() << " "
            << mm->getTurnaroundDays() << "\n";
    }

    out << "................................................\n";

    // Statistics
    int doneCount = static_cast<int>(doneList.size());
    int abortedCount = static_cast<int>(abortedList.size());
    int totalMissions = doneCount + abortedCount;

    int totalN = 0, totalP = 0, totalD = 0;
    for (Mission* mm : doneList) {
        char t = mm->getType();
        if (t == 'N') ++totalN; else if (t == 'P') ++totalP; else if (t == 'D') ++totalD;
    }
    for (Mission* mm : abortedList) {
        char t = mm->getType();
        if (t == 'N') ++totalN; else if (t == 'P') ++totalP; else if (t == 'D') ++totalD;
    }

    int roverN = availablenRovers.getcount() + normalcheckupRovers.getcount();
    int roverP = availablepRovers.getcount() + polarcheckupRovers.getcount();
    int roverD = availabledRovers.getcount() + diggingcheckupRovers.getcount();
    int totalRovers = roverN + roverP + roverD;

    double sumW = 0.0, sumMD = 0.0, sumT = 0.0;
    for (Mission* mm : doneList) {
        sumW += mm->getWaitingDays();
        sumMD += mm->getDuration();
        sumT += mm->getTurnaroundDays();
    }
    double avgW = (doneCount > 0) ? (sumW / doneCount) : 0.0;
    double avgMD = (doneCount > 0) ? (sumMD / doneCount) : 0.0;
    double avgT = (doneCount > 0) ? (sumT / doneCount) : 0.0;
    double pctAvgW_over_AvgMD = (avgMD > 0.0) ? ((avgW / avgMD) * 100.0) : 0.0;

    // Heuristic for auto-aborted polar missions: aborted polar missions that are not marked as out-aborted
    int autoAbortedPolar = 0;
    for (Mission* mm : abortedList) {
        if (mm->getType() == 'P' && !mm->getisoutaborted()) ++autoAbortedPolar;
    }
    double pctAutoAbortedPolar = (totalP > 0) ? (100.0 * autoAbortedPolar / totalP) : 0.0;

    out << "Missions: " << totalMissions
        << " [N: " << totalN << ", P: " << totalP << ", D: " << totalD << "]"
        << " [" << doneCount << " DONE, " << abortedCount << " Aborted]" << "\n";

    out << "Rovers: " << totalRovers << " [N: " << roverN << ", P: " << roverP << ", D: " << roverD << "]\n";

    out << std::fixed << std::setprecision(2);
    out << "Avg Wdays = " << avgW << ", Avg MDUR = " << avgMD << ", Avg Tdays = " << avgT << "\n";
    out << "% Avg_Wdays / Avg_MDUR = " << pctAvgW_over_AvgMD << "%, Auto-aborted polar = " << pctAutoAbortedPolar << "%\n";

    out.close();
}