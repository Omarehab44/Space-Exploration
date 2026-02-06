#include <iostream>
#include "requests.h"
#include "Marstation.h"
#include "missions.h" 
using namespace std;


Request::Request(int requestDay, int missionID)
    : requestDay_(requestDay), missionID_(missionID)
{
}

Request::~Request() = default;

int Request::getRequestDay() const { return requestDay_; }
int Request::getMissionID() const { return missionID_; }

NewRequest::NewRequest(int requestDay, int missionID, char missionType, int targetLocation, int duration)
    : Request(requestDay, missionID),
    missionType_(missionType),
    targetLocation_(targetLocation),
    duration_(duration)
{
}

NewRequest::~NewRequest() = default;
char NewRequest::getMissionType() const { return missionType_; }
int NewRequest::getTargetLocation() const { return targetLocation_; }
int NewRequest::getDuration() const { return duration_; }

void NewRequest::Operate(marstation* station) {
    if (!station) return;
    Mission* m = new Mission(getMissionID(), missionType_, getRequestDay(), targetLocation_, duration_);
    station->InsertMission(m);
}
std::ostream& operator<<(std::ostream& out, const NewRequest* r)
{
    if (!r) {
        out << "<null Request>";
        return out;
    }
    out << "[R," << r->getMissionType() << "," << r->getRequestDay() << ","<<r->getMissionID()<<"]";
    return out;
}
