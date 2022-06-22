//@(#) MischbaresRezeptbuch.cpp

#include "MischbaresRezeptbuch.h"
#include <iostream>

#define BLACK       std::string("\u001b[30;1m")
#define LIGHTBLUE   std::string("\u001B[34;1m")
#define RESETCOLOR  std::string("\u001B[0m")
#define LINE        std::cout << BLACK << std::string (75,'-') << RESETCOLOR << std::endl;


MischbaresRezeptbuch::MischbaresRezeptbuch() : RecipeBook(0), myZutatenVerwalter(nullptr) {}


MischbaresRezeptbuch::MischbaresRezeptbuch(VorhandeneZutaten *zv) : RecipeBook(0) {
    std::cout << LIGHTBLUE << std::setw(25) << "" << "Rezepte vor dem Filtern" << RESETCOLOR << std::endl;
    browse();
    setZutatenVerwalter(zv);
    deleteRecipes();
}



void MischbaresRezeptbuch::browse() {
    LINE
    std::cout << "Es gibt " << this->getNumberOfRecipes() << " Cocktails" << std::endl;
    for (auto r : getRecipeList()) {
        std::cout << r->getMRecipeNumber() << ". ";
        r->browse();
        std::cout << std::endl;
    }
    LINE
}



bool MischbaresRezeptbuch::areAllIngredientsAvailable(Recipe *r) {
    for (int j = 0; j < r->getNoOfRecipeSteps(); j++) {
        std::string gesuchteZutat {r->getRecipeStep(j)->getZutat()};
        if (!ingredientExists(gesuchteZutat))
        {
            return false;
        }
    }
    return true;
}



bool MischbaresRezeptbuch::ingredientExists(const std::string &gesuchteZutat) const {
    for (int k = 0; k < myZutatenVerwalter->getAnzahlVorhandeneZutaten(); k++) {
        if (myZutatenVerwalter->getZutat(k) == gesuchteZutat) {
            return true;
        }
    }
    return false;
}



void MischbaresRezeptbuch::setZutatenVerwalter(VorhandeneZutaten *zv) {
    myZutatenVerwalter = zv;
}




void MischbaresRezeptbuch::deleteRecipes() {
    std::vector<int> del;
    for (auto r : getRecipeList()) {
        bool ok = areAllIngredientsAvailable(r);
        //Recipe *r = getRecipe(i);
        if (!ok)
        {
            del.push_back(r->getMRecipeNumber());
        }
    }
    deleteNoExistingRecipe(del);
}



void MischbaresRezeptbuch::deleteNoExistingRecipe(std::vector<int> &del) {
    PreDeletion_RecipesNr = getNumberOfRecipes();
    for(auto to_delete : del)
    {
        deleteRecipe(to_delete);
    }
}