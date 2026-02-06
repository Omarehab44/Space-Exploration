#pragma once
#include "linkedqueue.h"
#include <memory>
#include "missions.h"


class marstation;
class Mission;

class Request {
public:
    Request(int requestDay, int missionID);
    virtual ~Request();
    int getRequestDay() const;
    int getMissionID() const;
    virtual void Operate(marstation* station) = 0;

private:
    int requestDay_;
    int missionID_;
};

class NewRequest : public Request {
public:
    NewRequest(int requestDay, int missionID, char missionType, int targetLocation, int duration);
    virtual ~NewRequest();

    char getMissionType() const;
    int getTargetLocation() const;
    int getDuration() const;



    virtual void Operate(marstation* station) ;

private:
    char missionType_;
    int targetLocation_;
    int duration_;

};
ostream& operator<<(std::ostream& out, const NewRequest* r);

