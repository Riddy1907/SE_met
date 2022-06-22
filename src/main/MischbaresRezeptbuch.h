//@(#) MischbaresRezeptbuch.h

#ifndef MISCHBARESREZEPTBUCH_H_H
#define MISCHBARESREZEPTBUCH_H_H

#include "Recipe.h"
#include "RecipeBook.h"
#include "VorhandeneZutaten.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // fuer exit() unter Linux

/**
 * @class MischbaresRezeptbuch
 * @brief MischbaresRezeptbuch manages available Cocktails
 * A MischbaresRezeptbuch browses all kinds of Cocktails,
 * sorts the available ones by deleting those that their Ingredients are
 * partially or totally unavailable
 * and displays them.
 */

class MischbaresRezeptbuch : public RecipeBook {
public:
    /**
    * @brief Standard Ctor to provide test functions
    */
    MischbaresRezeptbuch();

    /** @brief Constructor that creates a MischbaresRezeptbuch
    * @param ze pointer to the available Ingredients
    * @return pointer to the created MischbaresRezeptbuch object
    *
    * This method creates a MischbaresRezeptbuch.
    * It uses temporarily an object of the class Initialisierer
    * to initialize the list of recipes. After that the
    * Initialisierer is destroyed.
    */
    explicit MischbaresRezeptbuch(VorhandeneZutaten *ze);

    /**
     * @return amount of all recipes read
     * irrespective of being Prepareable or not
     */
    //int get_PreDeletion_RecipesNr() const;



    /**
     * @brief shows all kinds of Recipes and their Ingredients
     * @return void
     */
    void browse();

    /**
    * @brief looks for Ingredients and sets the 'exists' flag according to that
    * @return bool
    */
    bool areAllIngredientsAvailable(Recipe *r);

    /**
    * @brief checks if Ingredients needed for Mixing are available
    * @return bool
    */
    bool ingredientExists(const std::string &gesuchteZutat) const;

    /**
    * @brief deletes the given Elements that don't exist
    * @return void
    */
    void deleteNoExistingRecipe(std::vector<int> &del);

private:
    /**
     * @brief a pointer to the object that contains the available Ingredients
     */
    VorhandeneZutaten *myZutatenVerwalter;

    int PreDeletion_RecipesNr = 0;

    ///! Unused list of member pointers to Recipe Objects
    //std::vector<Recipe *> m_rezepte;


    /**                 ***NEW***
    * @brief deletes Recipes if they don't exist
    * it looks through the recipe book and checks if all required ingredients exist
    * if ingredients aren't there, it deletes the recipe from the recipe book
    * if a recipe was deleted the loop is set back to one
    */
    void deleteRecipes();


    /**                 ***NEW***
    * @brief this method sets up a ZutatenVerwalter by passing a pointer of Vorhandene Zutaten
    */
    void setZutatenVerwalter(VorhandeneZutaten *ze);

};

#endif
