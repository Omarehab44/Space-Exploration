
#pragma once
#include "prionode.h"
#include <iostream>
#include "missions.h"
#include "rovers.h"


template <typename T>
class priQueue
{
    priNode<T>* head;
    int count = 0;
public:
    priQueue() : head(nullptr) {}

    ~priQueue() {
        T tmp;
        int p;

        while (dequeue(tmp, p));
    }


    void enqueue(const T& data, int priority) {
        priNode<T>* newNode = new priNode<T>(data, priority);

        if (head == nullptr || priority > head->getPri()) {

            newNode->setNext(head);
            head = newNode;
            return;
        }

        priNode<T>* current = head;
        while (current->getNext() && priority <= current->getNext()->getPri()) {
            current = current->getNext();
        }
        newNode->setNext(current->getNext());
        current->setNext(newNode);
        count++;
    }

    bool dequeue(T& topEntry, int& pri) {
        if (isEmpty())
            return false;

        topEntry = head->getItem(pri);
        priNode<T>*  temp = head;
        head = head->getNext();
        delete temp;
        count--;
        return true;
    }

    bool peek(T& topEntry, int& pri) {
        if (isEmpty())
            return false;

        topEntry = head->getItem(pri);
        return true;
    }

    bool isEmpty() const {
        return head == nullptr;
    }
    int getcount() const {
        return count;
    }


 
    void print() const {

        int cnt = 0;
        priNode<T>* cur = head;
        while (cur) { ++cnt; cur = cur->getNext(); }

        cout << cnt << " Missions/Rovers: ";
        cur = head;
        bool first = true;
        while (cur) {
            int pri;
            T item = cur->getItem(pri); 
            Mission* m = static_cast<Mission*>(item);
            int mid = m ? m->getID() : 0;
            int rid = 0;
            int days = 0;

            if (m) {
                if (m->getAssignedRover() != nullptr) {
                    rid = m->getAssignedRover()->getid();
                }
                
                if (m->getLaunchDay() > 0 && m->getFinishDay() > 0) {
                    days = m->getFinishDay() - m->getLaunchDay();
                    if (days < 0) days = m->getDuration();
                }
                else {
                    days = m->getDuration();
                }
            }

            if (!first) cout << " ";
            cout << "[" << mid << "/" << rid << "," << days << "days]";
            first = false;
            cur = cur->getNext();
        }
        cout << endl;
    }
};