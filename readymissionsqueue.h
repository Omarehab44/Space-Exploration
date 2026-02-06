#pragma once
#include "LinkedQueue.h"
#include"rovers.h"
#include"missions.h"

class marstation;

class readynormalmission : public LinkedQueue<Mission*>
{
public:
	void abortmissions(int missionID, marstation* station);

};