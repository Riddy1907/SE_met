//@(#) DeviceVerwalter.h

#ifndef DEVICEVERWALTER_H_H
#define DEVICEVERWALTER_H_H

#include <string>
#include <map>

#include "InternalDevice.h"
#include "VorhandeneZutaten.h"
#include "Dosierer.h"
#include "Mixer.h"
#include "Stampfer.h"
#include "Schuettler.h"
#include "Entleerer.h"
#include "Waage.h"
#include "Recipe.h"


/** @class DeviceVerwalter
 * @brief Deviceverwalter manages our intern Hardware
 *
 */

class DeviceVerwalter {

public:
    /**
     * @brief Constructor that creates a DeviceVerwalter
     * @param ze is a VorhandeneZutaten object pointer
     */
    explicit DeviceVerwalter(VorhandeneZutaten *ze);

    /**
    * @brief Copy constructor
    */
    DeviceVerwalter(const DeviceVerwalter &copy);

    /** @brief to empty the device
     * waits for a m_value menge to empty the device
     * @param menge a float variable for the amount that has to get empty
     */
    void entleeren(const float &menge);

    /**
     * cleans the device and gives a message when it's finished
     */
    void putzen(Recipe *rzpt);

    /**
     * expects a string zutat and gives back the matching device
     * when there is no matching device it returns nullptr
     * @param zutat
     * @return returns a specific device for the ingredient or returns a nullpointer
     */
    std::vector<InternalDevice*> getDevice(const std::string &zutat);

    /**
     * @brief gives back the matching devices vector
     * @param zutat name
     * @return returns a specific device for the ingredient or returns a nullpointer
     * when there is no matching device it returns nullptr
     */
    std::vector<InternalDevice *> getDevices(std::string zutat);

    /** @brief Destructor that deletes DeviceVerwalter
     */
    virtual ~DeviceVerwalter();


    /** @brief Toggles the bool value in the Entleerer
   */
  void ToggleEntleererProper();


    /** @brief Returns the amount of resources left for a given zutat
     * @param zutat - to be checked
     * @return float - the left amount of the given Zutat
     *
    */
  float get_left_amount(std::string zutat);


private:


    /**
     * @brief sets ingredients into object "m_ZutatenVerwalter"
     * @param ze
     */
    void setZutatenVerwalter(VorhandeneZutaten *ze);

    /**
     * @brief defines a map "myDevices" as a pointer
     */
    std::multimap<std::string, InternalDevice*> *myDevices;

    /**
     * @brief defines m_Entleerer to be a pointer to Entleerer
     */
    Entleerer *m_Entleerer;

    /**
     * @brief defines m_Mixer to be a pointer to Mixer
     */
    Mixer *m_Mixer;

    /**
     * @brief defines m_Stampfer to be pointer to Stampfer
     */
    Stampfer *m_Stampfer;

    /**
     * @brief defines m_Schuettler to be a pointer to Schuettler
     */
    Schuettler *m_Schuettler;

    /**
     * @brief defindes m_ZutatenVerwalter to be a pointer to VorhandeneZutaten
     */
    VorhandeneZutaten *m_ZutatenVerwalter;

    /**
     * @brief defines m_Waage to be a pointer to Waage
     */
    Waage *m_Waage;

    void getStandardDevices();

    void Get_Or_Create_Entleerer();

    void Get_Or_Create_Stampfer();

    void Get_Or_Create_Schuettler();

    void Get_Or_Create_Mixer();
};

#endif
