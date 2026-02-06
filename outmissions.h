#pragma once
#include "prioqueue.h"
#include"rovers.h"
#include"missions.h"

class marstation;

class OUT_PriQueue : public priQueue<Mission*> {


public:

     void AbortoutMission(int missionID, marstation* p); 



};
