
#include <algorithm>
#include <iostream>

#include "Recipe.h"

#define GREEN std::string("\u001b[32m")
#define RED std::string("\u001b[31m")
#define RESETCOLOR std::string("\u001B[0m")


Recipe::Recipe(void) {
    m_RecipeStep.clear();
    m_Name = "";
    m_RecipeNumber = -1;
    m_Mischbar = true;
}

Recipe::~Recipe() {
    for (int i = this->getNoOfRecipeSteps() - 1; i >= 0; i--) {
        delete this->getRecipeStep(i);
    }
}

int Recipe::getNoOfRecipeSteps() {
    return (m_RecipeStep.size());
}

RecipeStep *Recipe::getRecipeStep(size_t i) {
    if (i > m_RecipeStep.size()) return NULL;
    else {
        std::list<RecipeStep *>::iterator p; // Iterator
        advance(p = m_RecipeStep.begin(), i); // p zeigt jetzt auf das i-te Element
        return (*p); // Adresse vom Wert von p - also den Pointer auf den der Iterator zeigt
    }
}

std::string Recipe::getName(void) const {
    return m_Name;
}

void Recipe::setName(const std::string &Name) {
    this->m_Name = Name;
}

void Recipe::browse() {
    if (this->isMischbar()) {
        std::cout << GREEN << std::setw(15) << std::left << m_Name << ": " << RESETCOLOR;
    } else {
        std::cout << RED << std::setw(15) << std::left << m_Name << ": " << RESETCOLOR;
    }
    for (int i = 0; i < this->getNoOfRecipeSteps(); i++) {
        if (i > 0) std::cout << ", ";
        std::cout << getRecipeStep(i)->getZutat();
    }
}


void Recipe::appendStep(std::string z, float m) {
    RecipeStep *t;
    t = new RecipeStep;
    t->setZutat(z);
    t->setMenge(m);
    m_RecipeStep.push_back(t);
}

int Recipe::getMRecipeNumber() const {
    return m_RecipeNumber;
}

void Recipe::setMRecipeNumber(int mRecipeNumber) {
    m_RecipeNumber = mRecipeNumber;
}


void Recipe::setMischbar(bool mischbar) {
    m_Mischbar = mischbar;
}


bool Recipe::isMischbar() {
    return m_Mischbar;
}


