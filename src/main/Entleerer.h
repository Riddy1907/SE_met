//@(#) Entleerer.h

#ifndef ENTLEERER_H_H
#define ENTLEERER_H_H

#include <iostream>

#include "floatComparator.h"
#include "Observer.h"
#include "InternalDevice.h"
#include "Waage.h"

static const std::string ENTLEERER_NAME ("Entleerer");
/**
 * @class Entleerer
 * @brief Entleerer simulates the draining process
 * Entleerer is responsible for the emptying process
 * and for the simultaneous Update of the Scales.
 */

class Entleerer : public InternalDevice, public Observer {
public:
    /** @brief Constructor that creates an Entleerer object
    * @param GrammProZeiteinheit the amount of grams that are to be processed in a time unit
    * @param dosierzeitInMS represents the time unit in milli seconds
    * @param myWaage represents the scales
    * @return A pointer to the created Entleerer
    *
    * This method creates an Entleerer object.
    * It creates a reference to the scales object to get it simultaneously updated.
    */
    Entleerer(float GrammProZeiteinheit, int dosierzeitInMS, Waage * myWaage);
    /** @brief Destructor that deletes the Entleerer
    */
    ~Entleerer();
    /**
     * @brief a pubilc function to update the scales simultaneously
     * @return void
     */
    void update() override;

    /**
     * @brief represents the main draining function that the Entleerer does
     * @param value represents the Grams of liquid that needs to be emptied
     * @return void
     */
    void doIt(float value);

    /**
    * @brief a function to see if a float point value can be considered unequal to zero
    * @param weight - the float point value to be compared to zero
    * @return bool - true as long as m_weight is not Zero
    */
    bool isNotZero(float weight);


    /** @brief Returns the name of the object
    */
    std::string getName() override;


    /**
     * @brief toggles the m_Proper Variable of this entleerer
     */
    void toggleMProper();

private:
   /**
   * @brief represents the grams that can be processed in a timeunit
   */
    float m_grammProSekunde;

    /**
     * @brief represents a pointer to the Scales object that needs to be simultaneously updated
     */
    Waage * m_Waage;

    /**
 * @brief True if the last cocktail was mixxed properly, false if not
 */
    bool m_Proper = true;

    /**
     * @brief shows how much weight the Entleerer has
     */
    float m_value;

};

#endif
