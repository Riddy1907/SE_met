//@(#) CocktailPro.cpp

#include "CocktailPro.h"
#include <string>

#define RED std::string("\u001b[31m")
#define RESETCOLOR std::string("\u001B[0m")
#define LIGHTBLUE std::string("\u001B[34;1m")

CocktailPro::CocktailPro(int argc, char **param) {
    this->m_modus = 'I'; // interaktives, normales Mischen
    m_ZutatenVerwalter = new VorhandeneZutaten;
    m_MischbaresRezeptbuch = new MischbaresRezeptbuch(m_ZutatenVerwalter);
    m_DeviceVerwalter = new DeviceVerwalter(m_ZutatenVerwalter);
    m_CocktailZubereiter = new CocktailZubereiter(m_DeviceVerwalter);

    if (argc == 2) {// this has to be changed later
        if (std::string(param[1]) == "-D") {
            this->m_modus = 'D';
            //this->demo();
        } else if (std::string(param[1]) == "-M") {
            this->m_modus = 'M';
            //Memorycheck
        } else { // Parameter => Turbo an
            this->m_modus = 'T';
        }
    }
}

CocktailPro::~CocktailPro() {
  delete m_CocktailZubereiter;
  delete m_DeviceVerwalter;
  delete m_MischbaresRezeptbuch;
  delete m_ZutatenVerwalter;
}

void CocktailPro::start() {
  switch (this->m_modus) {
    case 'M': // memory check (just create and delete CocktailPro)
        std::cerr << "Running Valgrind!?" << std::endl;
        break;
    case 'D': // set Turbo and continue in interactive Mode
        //Timer::getInstance()->set_Turbo(10);
        Timer::getInstance()->set_Turbo(1000);
        this->demo(1);
        break;
    case 'T': // set Turbo and continue in interactive Mode
        Timer::getInstance()->set_Turbo(10);
        continueMixing(false);
        break;
    default:
        continueMixing(false);
  }
}

void CocktailPro::continueMixing(bool Testing)
{
    while (m_continueMixingBool)
    {

        check_Zutaten_Status_For_All_Recipes();

        int cocktailNo = getInteger();
        Recipe *recipePtr = m_MischbaresRezeptbuch->getRecipe(cocktailNo);
        if (recipePtr != nullptr)
        {
            m_CocktailZubereiter->cocktailZubereiten(recipePtr);
        }
        else{
            std::cout << RED << "Falsche Cocktailnummer!" << RESETCOLOR << std::endl;
        }
        if(Testing)
        {
            break;
        }
    }
}

void CocktailPro::demo(int cocktailNo) {
    int max = m_MischbaresRezeptbuch->getNumberOfRecipes();
    if (cocktailNo >= 0 && cocktailNo <= max) {
        Recipe *rezeptptr = m_MischbaresRezeptbuch->getRecipe(cocktailNo);
        std::cout << rezeptptr->getName() << std::endl;
        m_CocktailZubereiter->cocktailZubereiten(rezeptptr);
    } else {
        std::cout << RED << "Falsche Cocktailnummer!" << RESETCOLOR << std::endl;
    }
}

int CocktailPro::getInteger() {
    int input;
    while (true)
    {

        std::cout << LIGHTBLUE << "\n\n" << std::setw(25) << "" << "Mischbare Rezepte" << RESETCOLOR << std::endl;
        m_MischbaresRezeptbuch->browse();
        std::cout << "Was haetten Sie denn gern? (-1 zum Verlassen)\n";
        std::string choice = "";
        std::cin >> choice;
        input = input_Validation(choice);
        if(input != -1)
            break;
    }
    return input;
}

int CocktailPro::input_Validation(const std::string &choice) {
    if(Check_String_To_be_integer_or_minus_sign(choice))
    {
        if(std::stoi(choice) == -1)
        {
            exit(0);
        }
        return std::stoi(choice);
    }
    else
    {
        std::cout << RED << "MEEEP! Too many fingers on keyboard error!" << RESETCOLOR << std::endl;
        return -1;
    }
}


bool CocktailPro::Check_String_To_be_integer_or_minus_sign(const std::string &s) {
    std::string::const_iterator it = s.begin();
    while (is_number_and_negative(s, it))
    {
        ++it;
    }
    return !s.empty() && it == s.end();
}


bool CocktailPro::is_number_and_negative(const std::string &s, std::string::const_iterator &it) const
{
    return (it != s.end() && isdigit(*it)) || (it == s.begin() && ((*it) == '-'));
}





void CocktailPro::check_Zutaten_Status_For_All_Recipes() {

    for (auto rzpt : m_MischbaresRezeptbuch->getRecipeList()) {
        for (int i = 0; i < rzpt->getNoOfRecipeSteps(); i++) {
            RecipeStep *step = rzpt->getRecipeStep(i);
            std::string stepName = step->getZutat();

            std::set<std::string> stepsToIgnore{"Stampfen", "Mischen", "Schuetteln"};

            if(stepsToIgnore.find(stepName) != stepsToIgnore.end())
            {
                break;
            }

            float neededAmount = step->getMenge();
            float AmountLeft = m_DeviceVerwalter->get_left_amount(stepName);
            bool enoughQuantity = AmountLeft >= neededAmount;



            if (!enoughQuantity) {
                rzpt->setMischbar(false);
                break;
            }
        }


    }
}

