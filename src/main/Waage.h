//@(#) Waage.h

#ifndef WAAGE_H_H
#define WAAGE_H_H

#include "Subject.h"


/**
 *
 *  @class Waage
 *
 *  @brief The Waage class is used for the weigh-in of the ingredients
 *
 *  This class will weigh-in the resources dropped by the Dosierer.
 *  @see Dosierer
 *  This class will furthermore inherit the Subject class.
 *  @see Subject
 */
class Waage : public Subject {
 public:
    /** @brief A constructor for Waage
    */
    Waage();


    /** @brief A method used to add a specific amount for the m_weight
    * @param [in] weight_Change - a variable which holds the amount of m_weight which will be added to m_weight.
    *
    * increases the m_weight and the m_deltaweight.
    */
    void changeWeight(float weight_Change);

      /** @brief A method used to put the currently displayed m_weight to zero.
    *
    * @return This function will return the new m_deltaweight which is zero.
    *
    * This method will change the m_deltaweight to zero.
    */
    float tara();

      /** @brief A method used to get the current m_weight.
    *
    * @return This function will return the current m_weight.
    *
    * This method will return the variable m_weight.
    */
    float getWeight();

      /** @brief A method used to get the currently displayed m_weight.
    *
    * @return This function will return the currently displayed m_weight.
    *
    * This method will return the variable m_deltaweight.
    */
    float getDelta();

    /** @brief A constructor for Waage
    */
    virtual ~Waage();


private:

    /**
    * This float will hold the total m_weight which is currently on the m_weight
    *
    */
    float m_weight;

    /**
    * This float will hold the m_weight difference between the last tara and the m_weight difference till then.
    *
    */
    float m_deltaweight;
};

#endif
