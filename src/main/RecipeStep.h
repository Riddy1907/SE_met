#ifndef _REZEPTSCHRITT_H_472
#define _REZEPTSCHRITT_H_472

#include <list>
#include <string>

/**
 * @class RecipeStep
 *
 * @brief RecipeStep is a pair of an ingredient and the amount
 *
 * A RecipeStep knows which ingredient and how much
 * of it is needed
 * You can ask for the ingredient and the amount
 * or you can set them to according values
 *
 */
class RecipeStep {
  /**
  * m_Zutat
  * This represents the ingredient
  *
  * m_Menge
  * This represents the amount of the ingredient
  */
 private:
    std::string m_Zutat;

    float m_Menge;

 public:
    /** @brief Constructor that creates a RecipeStep
    * @return A pointer to the created Recipe
    *
    * This method creates a RecipeStep
    * with an empty string, representing the ingredient,
    * and an amount of 0
    */
    RecipeStep(void);

    /** @brief Destructor that deletes the RecipeStep
    */
    ~RecipeStep();

    /** @brief Returns the ingredient
    * @return A string as the name of the ingredient in this RecipeStep
    */
    std::string getZutat(void) const;

    /** @brief Returns the amount
    * @return A float as the amount of the ingredient in this RecipeStep
    */
    float getMenge(void) const;

    /** @brief Sets the ingredient name
    * @param [in] Zutat is a string for the ingredient
    *
    * This method sets the name of the ingredient according to m_Zutat
    */
    void setZutat(const std::string& Zutat);


    /** @brief Returns the ingredient amount
    * @param [in] Menge is a float for the amount of the ingredient
    *
    * This method sets the amount of the ingredient according to m_Menge
    */
    void setMenge(float Menge);

};
#endif
