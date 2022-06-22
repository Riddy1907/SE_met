//@(#) Observer.h


#ifndef OBSERVER_H_H
#define OBSERVER_H_H

/**
 * @interface Observer
 * @brief Observer is a passive category of objects that react to actions.
 */

class Observer {
public:
  //! A pure virtual member.
  /**
   * @brief to be called when an action is to be triggered for this passive object.
   * @return void
   */
    virtual void update() = 0;

};

#endif
