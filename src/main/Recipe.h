#ifndef _REZEPT_H_479
#define _REZEPT_H_479

#include "RecipeStep.h"

#include <list>
#include <string>
#include <iomanip>

/**
 * @class Recipe
 *
 * @brief Recipe is a collection of recipe steps
 *
 * A Recipe knows a list of recipe steps
 * You can ask for the amount of recipe steps needed,
 * get a pointer to a specific recipe step by index,
 * browse through all recipe steps and see their ingredients,
 * append recipe steps and
 * get or change the name of a recipe
 *
 */
class Recipe {
    /**
    * m_RecipeStep
    * This is the list of recipe steps that the Recipe contains
    *
    * m_Name
    * This is the name of the recipe
    *
    */
private:

    std::list<RecipeStep *> m_RecipeStep;

    std::string m_Name;

    int m_RecipeNumber;

    bool m_Mischbar;

public:

    /**
     * @brief sets the m_Mischbar variable to true
     * if recipe can be successfully prepared
     * @param mischbar
     */
    void setMischbar(bool mischbar);

    /**
     * @brief That's the Recipe status
     * True -> recipe can be mixed
     * false -> can not be mixed because
     * ingredients not available
     */
    bool isMischbar();

    /** @brief Constructor that creates a Recipe
    * @return A pointer to the created Recipe
    *
    * This method creates a Recipe
    * The list of recipe steps gets cleared.
    */
    Recipe(void);

    /** @brief Destructor that deletes the Recipe
    */
    ~Recipe();

    /** @brief Returns the number of recipe steps
    * @return The number of recipes in the Recipe
    */
    int getNoOfRecipeSteps();

    /** @brief Sets the RecipeNumber to make the numbers consistent
    *   @param mRecipeNumber - The number to be set.
    */
    void setMRecipeNumber(int mRecipeNumber);

    /** @brief Returns the number of recipe in the RecipeBook
    * @return The number of recipe in the RecipeBook
    */
    int getMRecipeNumber() const;

    /** @brief fetches the i-th recipe step
    * @param [in] i a positive integer for the i-th recipe step
    * @return A pointer to the requested recipe step object, NULL for invalid i
    *
    * This method returns the i-th recipe step;
    * where i is an integer from 0 to n-1
    * where n is the number of recipe steps in the Recipe
    */
    RecipeStep *getRecipeStep(size_t i);

    /** @brief fetches the i-th recipe step
    *
    * @return A constant string that displays the name of the recipe
    */
    std::string getName(void) const;

    /** @brief set the name of the recipe
    * @param [in] &Name is a constant string
    *
    * This method sets the name of the recipe according to Name;
    * where Name is a const string&
    */
    void setName(const std::string &Name);

    /** @brief creates a new recipe step and appends it at the back of the recipe steps list
    * @param [in] z is a string for the ingredient name;
    * @param [in] m is a float for the amount of z
    *
    * This method creates a new recipe step;
    * where z is an ingerdient and
    * where m is the amount of the ingredient
    * and pushes it at the end of the current recipe step list
    */
    void appendStep(std::string z, float m);

    /** @brief shows the ingredients needed for every recipe step
    *
    * This method prints a list of the ingredient for every recipe step
    *
    */
    void browse();
};

#endif
