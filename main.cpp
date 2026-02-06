#include <iostream>
#include "Marstation.h"
#include <fstream>
#include <sstream>
#include "requests.h"
using namespace std;

int main() {

	/*marstation station;*/
	UI u;
	OUT_PriQueue outMissions;
	readynormalmission ReadynMissions;
	LinkedQueue<Mission*>  readypMissions;                  //data structures to be used  in the whole project
	LinkedQueue<Mission*>  readydMissions;
	priQueue<Mission*>  executeMissions;
	ArrayStack<Mission*>  Missionsdone;
	LinkedQueue<Request*>  Requests;
	LinkedQueue<Mission*>  AbortedMissions;
	priQueue<Mission*> backmissions;
	LinkedQueue<Rover*> availablepRovers;
	LinkedQueue<Rover*> availablenRovers;
	LinkedQueue<Rover*> availabledRovers;
	LinkedQueue<Rover*> normalcheckupRovers, polarcheckupRovers, diggingcheckupRovers;
	marstation MS;
	MS.simulate("input.txt");





	//Mission* mm1 = new Mission(5, 'N', 1000, 5, 1);  // ID = 5
	//Mission* mm2 = new Mission(7, 'N', 2000, 4, 1);  // ID = 7

	// 2️⃣ Put them in READY NORMAL LIST manually
	//MS.ReadynMissions.enqueue(mm1);
	//MS.ReadynMissions.enqueue(mm2);

	// 3️⃣ Print READY NORMAL before abort (without copying the queue)
	//cout << "READY NORMAL before abort:\n";
	//LinkedQueue<Mission*> backupReady;
	//Mission* temp;

	//while (!MS.ReadynMissions.isEmpty())
	//{
	//	MS.ReadynMissions.dequeue(temp);
	//	cout << "Mission ID: " << temp->getID() << endl;
	//	backupReady.enqueue(temp);        // keep them safe
	//}

	// restore ready list
	//while (!backupReady.isEmpty())
	//{
	//	backupReady.dequeue(temp);
	//	MS.ReadynMissions.enqueue(temp);
	//}

	// 4️⃣ Abort mission with ID = 7
	//cout << "\nCalling MS.abort(7)...\n";
	//MS.abort(7);

	// 5️⃣ Print READY NORMAL after abort
	//cout << "\nREADY NORMAL after abort:\n";
	//while (!MS.ReadynMissions.isEmpty())
	//{
	//	MS.ReadynMissions.dequeue(temp);
	//	cout << "Mission ID: " << temp->getID() << endl;
	//	backupReady.enqueue(temp);
	//}
	// restore again (optional)
	//while (!backupReady.isEmpty())
	//{
	//	backupReady.dequeue(temp);
	//	MS.ReadynMissions.enqueue(temp);
	//}

	// 6️⃣ Print ABORTED missions list (from aborting ready missions)
	//cout << "\nABORTED missions list:\n";
	//LinkedQueue<Mission*> backupAbort;
	//while (!MS.AbortedMissions.isEmpty())
	//{
	//	MS.AbortedMissions.dequeue(temp);
	//	cout << "Mission ID: " << temp->getID() << endl;
	//	backupAbort.enqueue(temp);
	//}
	// restore aborted list (optional)
	//while (!backupAbort.isEmpty())
	//{
	//	backupAbort.dequeue(temp);
	//	MS.AbortedMissions.enqueue(temp);
	//}


	// ---------------------------------------------------------
	// OUTMISSIONS abort test (similar to the READY test above)
	// - create out-missions, abort one (moves to MS.backmissions), then
	//   move from backmissions -> AbortedMissions and print each stage.
	// ---------------------------------------------------------
	//Mission* om1 = new Mission(11, 'N', 1010, 10, 2); // ID = 11
	//Mission* om2 = new Mission(12, 'N', 1020, 20, 3); // ID = 12

	// Enqueue into MS.outMissions with sample priorities
	//MS.outMissions.enqueue(om1, 50);
	//MS.outMissions.enqueue(om2, 100);

	//cout << "\nOUT MISSIONS before abort (priQueue print):\n";
	//MS.outMissions.print();

	// Abort mission ID 12 from out-missions (moves it to MS.backmissions)
	//cout << "\nCalling MS.outMissions.AbortoutMission(12, &MS)...\n";
	//MS.outMissions.AbortoutMission(12, &MS);

	//cout << "\nOUT MISSIONS after abort (priQueue print):\n";
	//MS.outMissions.print();

	//cout << "\nbackmissions (where aborted out-missions are enqueued - priQueue print):\n";
	//MS.backmissions.print();

	// Now move from backmissions -> MS.AbortedMissions to simulate pipeline finishing
	//cout << "\nMoving missions from backmissions -> MS.AbortedMissions...\n";
	//Mission* mtemp = nullptr;
	//int pri = 0;
	//LinkedQueue<Mission*> backupBackMoved;
	//while (MS.backmissions.dequeue(mtemp, pri)) {
	//	cout << "Moved mission ID " << mtemp->getID() << " (priority " << pri << ") to AbortedMissions\n";
	//	MS.AbortedMissions.enqueue(mtemp);
	//	backupBackMoved.enqueue(mtemp); // keep a backup if we want to restore later
	//}

	// Print Aborted list that now contains out-aborted missions
	//cout << "\nABORTED missions list (including out -> back -> aborted):\n";
	//LinkedQueue<Mission*> backupAbortOut;
	//while (!MS.AbortedMissions.isEmpty())
	//{
	//	MS.AbortedMissions.dequeue(temp);
	//	cout << "Mission ID: " << temp->getID() << endl;
	//	backupAbortOut.enqueue(temp);
	//}
	// restore aborted list (optional)
	//while (!backupAbortOut.isEmpty())
	//{
	//	backupAbortOut.dequeue(temp);
	//	MS.AbortedMissions.enqueue(temp);
	//}

	return 0;
}