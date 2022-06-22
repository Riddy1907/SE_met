//@(#) CocktailZubereiter.h

#ifndef COCKTAILZUBEREITER_H_H
#define COCKTAILZUBEREITER_H_H

#include "Recipe.h"
#include "RecipeBook.h"
#include "DeviceVerwalter.h"
#include <algorithm>

#include <set>

/**
 * @class CocktailZubereiter
 * Bereitet den Cocktail nach den Rezeptschritten zu.
 */

class CocktailZubereiter {
public:

//    /**
//     * initialise stipulated waiting
//     * This function initiates the waiting process
//     * waitTime is how mush a program should wait before Time out happens
//     * fdset specifies the range of file descriptors to be tested.
//     * timeout specifies a maximum interval to wait for the selection to complete.
//     * integer value which represents how successful the process was
//     * -1 -> operation was a failure
//     * 0 -> operation was a success
//     */
//    int initStipWaiting(unsigned int waitTime, fd_set& fdset, struct timeval& timeout);

    /**
     * @brief prints a std::vector of strings to the screen
     * @param stringVector
     */
    void printVector (std::vector<std::string> &stringVector);

    /** @brief Constructor that creates a Cocktailzubereiter
     * @param dv
     */
    explicit CocktailZubereiter(DeviceVerwalter *dv);

    /**
     * this method starts the preperation of the cocktail
     * when the cocktail is made the method returns true
     * @param rzpt
     * @return returns true when cocktail is made
     */
    bool cocktailZubereiten(Recipe *rzpt);

    /**
    * @brief checks the current quantity Status of Zutaten and prints it out
    * @param zutatenNeedToRefill holds all ingredients that need to be refilled
    * @param rzpt the recipe that needs to be checked
    * @return 1 if status good otherwise 0
    */
    bool checkZutatenStatus(std::vector<std::string> &zutatenNeedToRefill, Recipe *rzpt) const;

    /**
     * @brief checks if enough ingredients are available in Dosierer
     * @param stepName that is requested
     * @param neededStepAmount amount of ingredient that is needed
     * @return bool if available amount >= need amount
     */
    bool enoughInDosiererFor(const std::string &stepName, float &neededStepAmount) const;

    /**
     * @brief modus in which the user has to confirm refillment
     * @param zutatenNeedToRefill contains all ingredients that need to be refilled
     */
    void refillModus(std::vector<std::string> &zutatenNeedToRefill);

    /**
     * @brief executeRecipe executes the Recipe
     * @param Testing - A bool only being used for testing purposes
     * @param rzpt - the recipe to be executed
     */
    void executeRecipe(Recipe *rzpt, bool Testing = false);

    /**
     * @brief fills all mentioned Dosierer
     * @param zutatenToRefill
     */
    void initiateRefillPro(std::vector<std::string> &zutatenToRefill);


private:
    /**
     * creates a pointer of DeviceVerwalter, we need for managing our device during
     * the preparation
     */
    DeviceVerwalter *m_DeviceVerwalter;


    /**
    * this bool will say if the Cocktail was properly made
    */
    bool m_Proper = true;


    /**
     * @brief - Checks if the Cocktail was properly made and displays an Error incase it didn't
     */
    void ProperlyMade();

    /**
     * @brief - Does the Entleeren Step, if the cocktail was dispatched in Properly made, the Entleerer displays a different message
     */
    void ProperEntleeren();


    /**
    * @brief Returns the StueckProZeit for a Given Dosierer
     * @return int - The StueckProZeit value
     * @param zutat - The Zutat for which the Dosierer has to be found
    */
    int GetStueckProZeit(const std::string &zutat);

    /**
    * @brief Performs the recipeStep and returns if it was succesful
    * @return bool - True if the Step was made, false if not.
    * @param available_Dosierer - The Dosierer for which the Step needs to be performed
    * @param menge - The Amount for the Dosierer
    * @param stckProZeit - a specific Value for a Device
    */
    bool DoRecipeStep(float menge, const std::vector<InternalDevice *> &available_Dosierer,
                      int stckProZeit);

    /**
    * @brief Checks a given string if it is a "yes"
    * @return bool - True if the string was yes, false if not.
    * @param input - string to be checked
    */
    bool isStringYes(const std::string &input) const;

    /**
     * @brief Performs the recipeStep for a Dosierer and returns if it was succesful
     * @return bool - True if the Step was made, false if not.
    * @param available_Dosierer - The Dosierer for which the Step needs to be performed
    * @param menge - The Amount for the Dosierer
    * @param stckProZeit - a specific Value for a Dosierer
    */
    bool DosiererStep(float menge, const std::vector<InternalDevice *> &available_Dosierer,
                      int stckProZeit);



    /**
     * @brief Performs the recipeStep for a Device and returns if it was succesful
     * @return bool - always true, cause these Steps cannot fail
    * @param available_Dosierer - The Dosierer for which the Step needs to be performed
    * @param menge - The Amount for the Dosierer
    */
    bool DeviceStep(float menge, const std::vector<InternalDevice *> &available_Dosierer) const;
};

#endif
