//@(#) Subject.cpp


#include "Subject.h"

void Subject::attach(Observer * observer) {
    this->m_observers.push_back(observer);
}

void Subject::detach(Observer * observer) {
    for (int i = m_observers.size() - 1; i >= 0; i--) {
        if (m_observers.at(i) == observer) {
            m_observers.erase(m_observers.begin() + i);
        }
    }
}

void Subject::notify() {
    for (int i = m_observers.size() - 1; i >= 0; i--) {
         m_observers.at(i)->update();
    }
}


