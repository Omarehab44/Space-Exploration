#include "UI.h"
// #include <windows.h> // Optional: Uncomment if you want to use Sleep() or system("cls")

using namespace std;

// 1. Get Mode: Returns 1 for Interactive, 2 for Silent
int UI::getMode()
{
    char choice;
    cout << "Select Mode:\n";
    cout << "1. Interactive Mode\n";
    cout << "2. Silent Mode\n";
    cout << "Enter Choice: ";
    cin >> choice;

    // CRITICAL: Clear the input buffer so the 'Enter' key doesn't skip Day 1
    cin.ignore(1000, '\n');

    // Simple check (defaults to Interactive if input is weird, or you can add a loop)
    if (choice == '2' || choice == 's' || choice == 'S')
    {
        return 2;
    }
    return 1;
}

void UI::printSilentStart()
{
    cout << "Silent Mode" << endl;
    cout << "Simulation Starts..." << endl;
}

void UI::printSilentEnd()
{
    cout << "Simulation ends, Output file created" << endl;
}

void UI::Wait()
{
    cout << "\nPress Enter to continue to the next day...";
    cin.get(); // Waits for user input
}

void UI::GetFileNames(string& inputFile)
{
    cout << "Enter input file name: ";
    cin >> inputFile;
}

void UI::PrintStatus(
    int currentDay,
    OUT_PriQueue& outMissions,
    readynormalmission& ReadynMissions,
    LinkedQueue<Mission*>& readypMissions,
    LinkedQueue<Mission*>& readydMissions,
    priQueue<Mission*>& executeMissions,
    ArrayStack<Mission*>& Missionsdone,
    LinkedQueue<NewRequest*>& Requests,
    LinkedQueue<Mission*>& AbortedMissions,
    priQueue<Mission*>& backmissions,
    LinkedQueue<Rover*>& availablepRovers,
    LinkedQueue<Rover*>& availablenRovers,
    LinkedQueue<Rover*>& availabledRovers,
    LinkedQueue<Rover*>& normalcheckupRovers,
    LinkedQueue<Rover*>& polarcheckupRovers,
    LinkedQueue<Rover*>& diggingcheckupRovers
)
{
    // Optional: clear screen for animation effect (Windows only)
    // system("cls"); 

    cout << "=================== Current Day: " << currentDay << " ===================\n";

    // Requests
    cout << Requests.getcount() << " Requests remaining: [";
    Requests.Print(10); // Assuming this handles the brackets/comma logic
    cout << "]" << endl;

    // Ready Lists
    cout << "=================== Ready List(s) ===================\n";
    // Assuming your print() methods inside queues handle commas but not brackets:
    cout << "NMs: [" << ReadynMissions.getcount() << "] "; ReadynMissions.print(); cout << "\n";
    cout << "PMs: [" << readypMissions.getcount() << "] "; readypMissions.print(); cout << "\n";
    cout << "DMs: [" << readydMissions.getcount() << "] "; readydMissions.print(); cout << "\n";

    // Rovers
    cout << "=================== Available Rovers List(s) ===================\n";
    cout << "NR: [" << availablenRovers.getcount() << "] "; availablenRovers.print(); cout << "\n";
    cout << "PR: [" << availablepRovers.getcount() << "] "; availablepRovers.print(); cout << "\n";
    cout << "DR: [" << availabledRovers.getcount() << "] "; availabledRovers.print(); cout << "\n";

    // OUT
    cout << "=================== OUT List(s) ===================\n";
    // Assuming print() handles the list details
    cout << "[" << outMissions.getcount() << "] "; outMissions.print(); cout << "\n";

    // EXEC
    cout << "=============== EXEC List(s) =================\n";
    cout << "[" << executeMissions.getcount() << "] "; executeMissions.print(); cout << "\n";

    // BACK
    cout << "=================== BACK List(s) ===============\n";
    cout << "[" << backmissions.getcount() << "] "; backmissions.print(); cout << "\n";

    // Aborted
    cout << "================ Aborted List(s) =================\n";
    cout << "[" << AbortedMissions.getcount() << "] "; AbortedMissions.print(); cout << "\n";

    // Checkup
    cout << "=============== Checkup List(s) ===============\n";
    cout << normalcheckupRovers.getcount() << " Normal Rovers: "; normalcheckupRovers.print(); cout << "\n";
    cout << polarcheckupRovers.getcount() << " Polar Rovers: "; polarcheckupRovers.print(); cout << "\n";
    cout << diggingcheckupRovers.getcount() << " Digging Rovers: "; diggingcheckupRovers.print(); cout << "\n";

    // Done
    cout << "============== DONE List(s) =================\n";
    cout << "[" << Missionsdone.getcount() << "] "; Missionsdone.print(); cout << "\n";

    cout << "==============================================\n";
}