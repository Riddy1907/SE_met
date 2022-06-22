//@(#) VorhandeneZutaten.h

#ifndef VorhandeneZutaten_H_H
#define VorhandeneZutaten_H_H

#include <string>
#include <map>
#include <vector>
#include <list>
#include <fstream>
#include <cstdlib> // fuer exit() unter Linux
#include <iostream>

/**
 *  Liest Zutaten aus Liste ein.
 *  Merkt sich in der Liste die Zutaten + Aggregatszustand.
 *
 */

/**
 *
 *  @class VorhandeneZutaten
 *
 *  @brief This class is used to printout the available ingredients.
 *
 *  This class will hold all the available ingredients and can print all of these out.
 *
 */
class VorhandeneZutaten {
public:
    /** @brief A constructor of the CocktailZubereiter
      *
      * This function will prepare an empty ingredient list and then call the lesen function
      * @see VorhandeneZutaten::lesen()
      */
    VorhandeneZutaten(void);





    /** @brief A destructor of the CocktailZubereiter
      *
      * This function will clear out the allocated memory for the Ingredients
      * @see VorhandeneZutaten::lesen()
      */
    virtual ~VorhandeneZutaten();


    /** @brief A function that will print out all the available ingredients
      * This function will go through all the Ingredients and print all of them out next to a number, used to call the getZutat function later.
      * @see VorhandeneZutaten::getZutat(int);
      */
    void browse();


    /** @brief A function that will return the ingredient at the called position.
      * @param [in] Index - an integer which is the position of the called Ingredient
      *
      * @return std::string, the name of the ingredient.
      */
    std::string getZutat(int Index);


    /** @brief A function which will get the amount of available Ingredients
      *
      * @return The amount of available ingredients.
      */
    int getAnzahlVorhandeneZutaten();

private:
    /**
    * @brief Copy Constructor
    */
    VorhandeneZutaten(const VorhandeneZutaten &copy);

    /**
    * @brief this function is used to call the function ZutatenDateiEinlesen.
    *
    * If in debug mode then debug Information will be read in instead of the functioncall to ZutatenDateiEinlesen
    */
    void lesen(bool DEBUG = m_DEBUG);


    /**
    * @brief this function will read in all the ingredients from a file specified in the param[in]
    * @param [in] myfile, this String will be used as a filename
    *
    *
    */
    virtual void ZutatenDateiEinlesen(const std::string &myfile = "zutaten.txt");


    /**
    * This Vector will hold all the available Ingredients
    *
    */
    std::vector<std::string> *m_zutaten;


    /**
    * This bool is an identifier if the CocktailPro is used in a DEBUG state or not.
    * false = not in Debug mode, true = in Debug mode
    */
    static const bool m_DEBUG = false;


    /**
    * This integer will hold the the amount of Dosierer in the CocktailPro
    * @see Dosierer
    *
    */
    int m_anzahlDosierer;
    std::string m_FileName;


    /**
    * @brief this function checks if a file can be opened and throws an exception if not
    * @param [in] in, This ifstream is the corresponding file to be checked
    *
    *
    */
    void CanFileBeOpened(const std::ifstream &in) const;

    /**
    * @brief this function will check if the string which is to be added to the m_Zutaten vector, is not empty before inserting it
    * @param [in] zeile, this string will be checked if it is empty before getting inserted into the m_Zutaten vector
    *
    *
    */
    void safeAddZutat(const std::string &zeile);

    std::string &WindowsLinuxStringCompability(std::string &zeile) const;
};

// To-DO: 	Hier könnte man den Default Parameter für die ZutatenDatei Einlesen schon einstellen
// 			Könnte glaub ich helfen

#endif
