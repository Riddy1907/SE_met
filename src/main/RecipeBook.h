#ifndef RECIPEBOOK_H_489
#define RECIPEBOOK_H_489

#include <fstream>
#include <sstream>

#include <cstdlib> // fuer exit() unter Linux

#include <iostream>
#include <vector>
#include <list>
#include <string>

#include "Recipe.h"

/**
 * @class RecipeBook
 *
 * @brief RecipeBook manages a collection of recipes
 *
 * A RecipeBook knows a list of recipes
 * You can ask for the number of recipes, query recipes by index
 * or delete a recipe
 *
 */
class RecipeBook {
    /**
    * This is the list of recipes that the RecipeBook manages
    *
    */
  private:
    std::list<Recipe *> m_Recipe;
public:

private:
    /**
     * 0 using Default values
     * 1 using File Stream
     */
    int m_choice {0};

    int m_current_Number = 1;

  public:

    /**
     * @brief sets Input type automatic of file input
     * @param choice boolean
     */
    void setChoice(bool choice);

    /**
     * @brief This function returns a List of all the available recipes
     * @return A list with all the available recipes
     */
    const std::list<Recipe *> &getRecipeList() const;

    /** @brief Constructor that creates a RecipeBook
    * @return A pointer to the created RecipeBook
    *
    * This method creates a RecipeBook.
    * It uses temporarily an object of the class Initialisierer
    * to initialize the list of recipes. After that the
    * Initialisierer is destroyed.
    */
    RecipeBook();

    /** @brief Constructor that creates a RecipeBook
     * @param choice : 0 for automatic or 1 for file input
    * @return A pointer to the created RecipeBook
    *
    * This method creates a RecipeBook.
    * It uses temporarily an object of the class Initialisierer
    * to initialize the list of recipes. After that the
    * Initialisierer is destroyed.
    */
    explicit RecipeBook(bool choice);

    /** @brief Destructor that deletes the RecipeBook
    */
    virtual ~RecipeBook();

    /** @brief Returns the number of recipes
    * @return The number of recipes in the RecipeBook
    */
    int getNumberOfRecipes();

    /** @brief fetches the i-th recipe
    * @param [in] i a positive integer for the i-th recipe
    * @return A pointer to the requested recipe object, NULL for invalid i
    *
    * This method returns the i-th recipe;
    * where i is an integer from 0 to n-1
    * where n is the number of recipes in the RecipeBook
    */
    Recipe *getRecipe(int i);

    /** @brief Deletes the i-th recipe from the RecipeBook
    * @param [in] i a positive integer for the i-th recipe
    * @return Boolean that indicates whether the deletion was successful
    *
    * This method deletes the i-th recipe from the RecipeBook.
    * And returns true if the deletion was successful (valid i).
    * For values of i that are invalid (i <0 or i>=n) the function return false.
    */
    bool deleteRecipe(int i);

    /** @brief Creates a Cocktail called Caipirinha
    *
    */
    void CreateCaipirinha() ;

    /** @brief Creates a Cocktail called Margarita
    *
    */
    void CreateMargarita() ;

    /** @brief Creates a Cocktail called Daiquiri
    *
    */
    void CreateDaiquiri() ;

    /** @brief Creates a Cocktail called Planters Punch
    *
    */
    void CreatePlantersPunch() ;

    /** @brief Creates a Cocktail called Caipiroska
    *
    */
    void CreateCaipiroska() ;

    /** @brief Creates a Cocktail called Caipirissima
    *
    */
    void CreateCaipirissima() ;

    /** @brief Creates a Cocktail called Cuban Island
    *
    */
    void CreateCubanIsland() ;

    /** @brief Creates a Cocktail called Martini James B
    *
    */
    void CreateMartiniJamesB() ;

    /** @brief Creates all the recipes if no recipe.csv file has been found
    *
    */
    void no_File_Recipes();

    /**
     * @brief determines how mush Ice goes in
     */
    void EisWuerfelRunden();


    /**
     * @brief Creates all recipes if recipe.csv file has been found
     * @param in :: the input file stream from we which zu read
     */
    void read_Recipes_From_File(std::ifstream& in);

};

#endif
