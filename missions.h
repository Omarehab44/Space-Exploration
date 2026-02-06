#pragma once
#include <iostream>
#include <ostream>


using namespace std;

class Rover;

class Mission {
private:
    int id;      
    char type;                 
    int readyDay;              
    int targetLocation;        
    int duration;              
    int launchDay;             
    int finishDay;             
    int waitingDays;           
    int turnaroundDays;        
	bool isoutaborted = false;
    Rover* assignedRover;      
    char state;                

public:
    
    Mission(int ID, char TYP, int RDAY, int TLOC, int DUR);

    
    int getID() const;
    char getType() const;
    int getReadyDay() const;
    int getTargetLocation() const;
    int getDuration() const;
    int getLaunchDay() const;
    int getFinishDay() const;
    int getWaitingDays() const;
    int getTurnaroundDays() const;
    Rover* getAssignedRover() const;
    char getState() const;
	void incrementwaitingdays();
    void setisoutaborted(bool s);
    bool getisoutaborted();
    void setLaunchDay(int day);
    void setFinishDay(int day);
    void setAssignedRover(Rover* rover);
    void setState(char newState);

	void incrementWaitingDays();
    void calculateWaitingDays();        
    void calculateTurnaroundDays();     

   
    string getTypeString() const;
    string getStateString() const;
    bool isReady(int currentDay) const;  
   

    
 

};
ostream& operator<<(ostream& out, const Mission* m);
