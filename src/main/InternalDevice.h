//@(#) InternalDevice.h

#ifndef INTERNALDEVICE_H_H
#define INTERNALDEVICE_H_H

#include "Timer.h"

/**
 * @class InternalDevice
 *
 * @brief InternalDevice provides basic functions for other main Devices
 *
 * InternalDevice simulates the clean process or
 * simulates the Time needed to complete some Process.
 */

class InternalDevice {
public:
    //! A pure virtual member.
    /**
    * @brief represents the main function of the inheriting device
    * @param value [] a float indicates a workload a main device should take on
    * @return void
    */
    virtual void doIt(float value) = 0;

    /**
    * @brief simulates a clean Process
    * @return void
    */
    void putzen();

    /** @brief Constructor that creates an InternalDevice
    * @return A pointer to the created InternalDevice
    *
    * This method creates an InternalDevice.
    *
    * It uses an object of the class Timer
    * to initialize the member pointer myTimer.
    * Member attribute dointIt gets an initial m_value of false
    * After that the myTimer is destroyed.
    */
    InternalDevice();

    /** @brief Destructor that deletes the InternalDevice
    */
    virtual ~InternalDevice();

    /** @brief Returns the name of the object
    */
    virtual std::string getName() = 0;

protected:
    /** @brief an integer timeunit in milli seconds to simulate the past time in the Simulation.
    */
    int m_zeiteinheit;

    /** @brief a bool attribute that indicates the functional status of the inheriting main device
    */
    bool m_doinIt;

    /** @brief a pointer to the Timer object which is responsible for the timing Simulation
    */
    Timer * m_Timer;
};

#endif
