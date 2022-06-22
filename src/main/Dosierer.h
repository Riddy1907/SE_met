//@(#) Dosierer.h

#ifndef DOSIERER_H_H
#define DOSIERER_H_H

#include <string>
#include <iostream>
#include <math.h>
#include "Observer.h"
#include "InternalDevice.h"
#include "Waage.h"

static const std::string DOSIERER_NAME ("Dosierer");

/**
 * @class Dosierer
 * @brief Dosierer manages to use the right amount of the ingredients
 *
 * it has a scale to m_weight and it can update the m_weight, when it changes
 */

class Dosierer : public InternalDevice, public Observer {
public:
  /** @brief Constructor that creates the Dosierer
   *
   * Dosierer expects the parameters g, ze, inhalt and wg
   * @param g as float
   * @param ze as an int
   * @param inhalt as a string
   * @param wg as a pointer Object to Waage
   */
    Dosierer(const float &g, const int &ze, const std::string &inhalt, Waage * wg);

    /** @brief returns the current fill level of the Dosierer
     * @return current fill level of the Dosierer
    */
    float getMFuellstandVariableProzent() const;

    /** @brief virtual void method that updates the dose until the right m_weight of the ingredient
     */
    virtual void update();

    /** @brief does the dosage of the ingredient and uses the variable gramm for this
     * @param gramm
     *
     */
    void doIt(float gramm);

    /** @brief Returns the name of the object
    */
    std::string getName() override;

    /**
     * @brief returns the amount in gram (m_grammProSekunde) per Second
     * @return the amount of m_weight per second as an integer
     */
    int getStueckProZeit();

    /**
     * @brief fills the Dosierer 100 percent
     * m_Fuellstand = 100
     */
    void refill();

private:
    /**
     * @brief holds the amount of m_weight per second
     */
    float m_gramPerSecond;
    /**
    * @brief defines m_Waage to be a pointer to Waage
    */
    Waage * m_Waage;

    void PasseGewichtAn(float gramm);

    /**
     * holds the m_weight of an ingredient
     */
    float m_weightOfIngredient;

    /**
     * holds the current fill level of the Dosierer
     */
    float m_FuellstandVariable = 100;

    /**
     * @brief holds the ingredient as a string
     */
    std::string m_inhalt;


    /**
    * @brief Passt die Fuellstand Variable so an, dass der Fuellstand niemals als kleiner 0 angegeben wird.
     * @returns float - to store the Fuellstand temporarly
    */
    float Fuellstand_Ausgabe_Niemals_Kleiner_Null();


    /**
    * @brief Gibt den derzeitigen Fuellstand aus.
    */
    void Gebe_Fuellstand_Aus();
};

#endif
