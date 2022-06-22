//@(#) Schuettler.h

#ifndef SCHUETTLER_H_H
#define SCHUETTLER_H_H

#include "InternalDevice.h"

#define SCHUETTLER_NAME std::string("Schuettler");

/**
 * @class Schuettler
 *
 * @brief Schuettler is a subclass of InternalDevice and as such
 * has all the functions and attributes from InternalDevice
 * Furthermore it implements the virtual method doIt(float time)
 *
 * A Schuettler is able to visualize the duration of its working process
 */
class Schuettler : public InternalDevice {
public:

    /** @brief Constructor that creates a Schuettler
    * @return A pointer to the created Recipe
    *
    * This method creates a Schuettler
    * by calling the standard constructor of the class InternalDevice
    * For more information see InternalDevice.h
    */
    Schuettler();

    /** @brief Visualizes the duration of an action of a Schuettler object
    * @param [in] time is a float representing a duration
    *
    * This method is the implementation of the virtual method void doIt(float m_value) from the
    * Superclass InternalDevice
    * It is used to visualize the duration of an activity
    * by printing chars (-> *) in static intervals of 1 Sec
    * to the screen, depending on the size of the parameter time
    */
    void doIt(float time);

    /** @brief Returns the name of the object
    */
    std::string getName() override;


private:
};

#endif
