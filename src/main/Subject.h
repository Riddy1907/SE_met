//@(#) Subject.h

#ifndef SUBJECT_H_H
#define SUBJECT_H_H

#include "Observer.h"

#include <vector>
#include <iostream>
/**
 *
 *  @class Subject
 *
 *  @brief The subject class used for the subject-observer-pattern
 *
 *  This Class provides a way to react to events happening in other objects without coupling to their classes.
 *  @see Observer
 */
class Subject {
public:
  /** @brief A method used to add an observer to the subject
    * @param [in] observer - a variable which will be put in the vector which holds all the attached m_observers
    *
    * A method used to add an observer to the subject used to notify it further down the line.
    */
    void attach(Observer * observer);

  /** @brief A method used to disconnect an observer to the subject
    * @param [in] observer - a variable which will be removed from the vector which holds all the attached m_observers
    *
    * A method used to disconnect an observer from the subject.
    */
    void detach(Observer * observer);

  /** @brief This method will notify all the attached Observers
    *
    * This method will call the function Observer::update() on all the attached Observers
    * @see Observer
    */
    void notify();

private:

  /**
   * This vector will hold the Pointer's toward all the attached m_observers
   *
   */
    std::vector<Observer *> m_observers;


};

#endif
