//@(#) CocktailPro.h

#ifndef COCKTAILPRO_H_H
#define COCKTAILPRO_H_H

#include "DeviceVerwalter.h"
#include "VorhandeneZutaten.h"
#include "MischbaresRezeptbuch.h"
#include "CocktailZubereiter.h"

#include <iomanip>

/**
 * @class CocktailPro
 *
 * @brief CocktailPro is the management class (Verwaltungsklasse) of the program
 *
 * CocktailPro has objects from the classes Cocktailzubereiter, DeviceVerwalter,
 * MischbaresRezeptbuch and VorhandeneZutaten
 * Here you can start the program
 *
 */

class CocktailPro {
    /**
     * these are the protected Objects you need for making a Cocktail
     */
protected:
    /**
     * defines a pointer to CocktailZubereiter
     */
    CocktailZubereiter *m_CocktailZubereiter;
    /**
     * defines a pointer to DeviceVerwalter
     */
    DeviceVerwalter *m_DeviceVerwalter;
    /**
     * defines a pointer to MischbaresRezeptbuch
     */
    MischbaresRezeptbuch *m_MischbaresRezeptbuch;
    /**
     * defines a pointer to VorhandeneZutaten
     */
    VorhandeneZutaten *m_ZutatenVerwalter;

    /**
     * holds the modus as a char
     */
    char m_modus;

    /**
     * sets continueMixing true so it doesnt stop after one mix
     */
    bool m_continueMixingBool = true;

    /**
     * @brief checks whether the input was a integer
     * @return the number of the user's input
     */
    int getInteger();

    /**
     * @brief starts a demo of CocktailPro with a specific sort
     */
    void demo(int cocktailNo);

public:
    /**
     * @brief Constructor for instantiation of an object CocktailPro
     * @param argc
     * @param turbo
     */
    CocktailPro(int argc, char **turbo);

    /**
   * @brief Copy Constructor
   */
    CocktailPro(CocktailPro &copy) = delete;

    /**
     * method to start the program
     */
    void start();


    /** @brief Destructor that deletes the CocktailPro
    */
    virtual ~CocktailPro();


private:
    /** @brief Unusable copy constructor, since this class allocates memory
    */
    CocktailPro(const CocktailPro &copy) = delete;

    /** @brief function used in Mixing process
     * @param Testing - In case of Testing purposes, set to true
    */
    void continueMixing(bool Testing);

    /** @brief checks if value is an integer
     * @param s - String to check for number
     * @return true, if is number, false, if not a number
     *
     */
    bool Check_String_To_be_integer_or_minus_sign(const std::string &s);

    /** @brief checks if the given string is an integer
    * @param choice - The to be tested string
    * @return -2, if not a number, the number, if Check_String_To_be_integer_or_minus_sign returns true
    *
    *
    */
    int input_Validation(const std::string &choice);

    /** @brief checks if the given char is an integer or a minus sign
    * @param it - Iterator over the the string to see if the string has ended
    * @param s - the string which the iterator belongs to
    * @return true - if either an integer or a minus sign
    *
    *
    */
    bool is_number_and_negative(const std::string &s, std::string::const_iterator &it) const;

    /** @brief checks all the Recipe if they are completely available
    */
    void check_Zutaten_Status_For_All_Recipes();


};

#endif

