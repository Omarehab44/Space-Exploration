#include "rovers.h"
#include <iostream>
using namespace std;

Rover::Rover()
{
	type = 'X';
	speed = 0;
	checkupduration = 0;
	completedmissions = 0;
	maxmissionsbeforecheckup = 0;
	available = true;
	incheck = false;
	availableday = 1;
	id = 0;
	assignrover = nullptr;
}

Rover::Rover(int i, char t, int s, int cd, int M)
{
	id = i;
	type = t;
	speed = s;
	checkupduration = cd;
	maxmissionsbeforecheckup = M;
	completedmissions = 0;
	available = true;
	incheck = false;
	availableday = 1;
	assignrover = nullptr;
}

char Rover::gettype() const
{
	return type;
}

int Rover::getspeed() const
{
	return speed;
}

int Rover::getcheckupduration()
{
	return checkupduration;
}

int Rover::getmissionscompleted() const
{
	return completedmissions;
}

int Rover::getmaxmissionsbeforecheckup()
{
	return maxmissionsbeforecheckup;
}

bool Rover::isavailable() const
{
	if (assignrover == nullptr && incheck == false)
		return available;
	else
		return false;
}

int Rover::getavailableday() const
{
	return availableday;
}



void Rover::setavailable(bool avail)
{
	available = avail;
}

void Rover::setavailableday(int day)
{
	availableday = day;
}

void Rover::setcheckupdays(int days)
{
	checkupduration = days;
}

void Rover::incrementmissionscompleted()
{
	completedmissions++;
}

void Rover::resetmissionscompleted()
{
	completedmissions = 0;
}

bool Rover::needscheckup() const
{
	
	return (completedmissions >= maxmissionsbeforecheckup);
}

void Rover::startcheckup(int currentday)
{
	available = false;
	incheck = true;
	availableday = currentday + checkupduration;
}

int Rover::calctraveldays(int distance) const
{
	double hrs = (double)distance / speed;
	double marsdays = hrs / 25.0;
	int days = (int)marsdays;
	if (marsdays > days)
	{
		days++;
	}
	return days;
}

ostream& operator<<(ostream& out, const Rover* r)
{
	if (r)
		out << "[" << r->getid() << "]" << " ";
	return out;
}

void Rover::assignmission(Mission* m)
{
	assignrover = m;
	available = false;
}

Mission* Rover::getassignedmission() const
{
	return assignrover;
}

void Rover::removeassignedmission()
{
	assignrover = nullptr;
}

Rover::~Rover()
{
}