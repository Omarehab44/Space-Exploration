#include "outmissions.h"
#include "Marstation.h"

void OUT_PriQueue::AbortoutMission(int missionID, marstation* p)
{
    priQueue<Mission*> tempoutqueue;  // MUST be priQueue!
    Mission* mission;
    int pri;

    while (!this->isEmpty())
    {
        this->dequeue(mission, pri);
        if (mission->getID() == missionID)
        {
            mission->setisoutaborted(true);

            // Release rover if assigned
            Rover* rover = mission->getAssignedRover();
            if (rover) {
                rover->removeassignedmission();
            }

            p->backmissions.enqueue(mission, pri);
        }
        else
        {
            tempoutqueue.enqueue(mission, pri);
        }
    }

    while (!tempoutqueue.isEmpty())
    {
        tempoutqueue.dequeue(mission, pri);
        this->enqueue(mission, pri);
    }
}