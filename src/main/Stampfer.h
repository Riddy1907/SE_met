//@(#) Stampfer.h

#ifndef STAMPFER_H_H
#define STAMPFER_H_H

#include "InternalDevice.h"

#define STAMPFER_NAME std::string("Stampfer");

/**
 * @class Stampfer
 *
 * @brief Stampfer is a subclass of InternalDevice and as such
 * has all the functions and attributes from InternalDevice
 * Furthermore it implements the virtual method doIt(float time)
 *
 * A Stampfer is able to visualize the duration of its working process
 *
 */
class Stampfer : public InternalDevice {
public:

    /** @brief Constructor that creates a Stampfer
    * @return A pointer to the created Recipe
    *
    * This method creates a Stampfer
    * by calling the standard constructor of the class InternalDevice
    * For more information see InternalDevice.h
    */
    Stampfer();

    /** @brief Visualizes the duration of an action of a Stampfer object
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
