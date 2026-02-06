#include "readymissionsqueue.h"
#include "Marstation.h"
class marstation;

void readynormalmission::abortmissions(int missionID, marstation* station)
{
	LinkedQueue<Mission*> tempqueue;
	Mission* abortedmission;

	while (!this->isEmpty())
	{
		this->dequeue(abortedmission);
		if (abortedmission->getID() == missionID)
		{
			station->AbortedMissions.enqueue(abortedmission);

		}
		else
		{
			tempqueue.enqueue(abortedmission);
		}
	}
	while (!tempqueue.isEmpty())
	{
		tempqueue.dequeue(abortedmission);
		this->enqueue(abortedmission);
	}

}