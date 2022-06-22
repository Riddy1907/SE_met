//@(#) Mixer.h

#ifndef MIXER_H_H
#define MIXER_H_H

#include <iostream>

#include "InternalDevice.h"
#include "floatComparator.h"

#define MIXER_NAME std::string("Mixer");
/**
 * @class Mixer
 *
 * @brief Mixers mix stuff.
 *
 * A mixer is a kitchen device that uses a gear-driven mechanism to rotate a set of "beaters" in a bowl containing the food or liquids
 * to be prepared by mixing them. Mixers help automate the repetitive tasks of stirring, whisking or beating.
 */
class Mixer : public InternalDevice {
public:

    /** @brief Constructor that creates a Mixer
    *
    */
    Mixer();

    /**
    * @brief The function for all InternalDevices to do their job
    * @param time - the amount of time for how long it shall mix the items
    *
    * This function mixes the ingredients previously inserted into the mixer
    */
    void doIt(float time);

    /**
    * @brief a function to see if a float point value can be considered unequal to zero
    * @param time - the float point value to be compared to zero
    * @return bool - true as long as time is not Zero
    */
    bool isNotZero(float time);

    /** @brief Returns the name of the object
    */
    std::string getName() override;

private:

};

#endif
