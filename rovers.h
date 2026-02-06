#pragma once
#include <iostream>
#include <ostream>
#include "missions.h"
using namespace std;
class Rover
{ 
private :
	char type;
	int speed;
	int checkupduration;
	int completedmissions;
	int maxmissionsbeforecheckup;
	bool available;
	int availableday;
	int id;
	bool incheck;
	Mission* assignrover;

public:
	Rover();
	Rover(int i,const char t, int s, int cd, int M);
	char gettype() const;
	int getspeed() const;     
	int getcheckupduration();
	int getmissionscompleted() const;
	int getmaxmissionsbeforecheckup();
	bool isavailable() const;
	int getavailableday() const;
	void setavailable(bool avail);
	void setavailableday(int day);
	void setcheckupdays(int days);
	void incrementmissionscompleted();
	bool needscheckup() const;
	void startcheckup(int currentday);
	int calctraveldays(int distance) const;
	void assignmission(Mission* m);
	Mission* getassignedmission() const;
	void removeassignedmission();
	void addrover(Rover* rover);
	int getid() const { return id; }
	void resetmissionscompleted();
	~Rover();
};
ostream& operator<<(ostream& out, const Rover* r);

