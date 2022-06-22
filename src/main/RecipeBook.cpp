/**********************************************************************************/
/*                                 Definitionsmodul                               */
/**********************************************************************************/


#include <algorithm>

#include "RecipeBook.h"
#define RESETCOLOR std::string("\u001B[0m")
#define RED std::string("\u001b[31m")

static const std::string FileName{"Rezepte.txt"};

RecipeBook::RecipeBook() {
    m_Recipe.clear();
    std::ifstream in;
    in.open(FileName, std::ios::in);

    // Falls das File nicht geöffnet werden konnte werden Dummy Rezepte eingelesen
    if (!in) {
        no_File_Recipes();
    }

    // Falls das File geöffnet werden kann werden die Rezepte aus der Datei eingelesen
    else {
        in.close();
        read_Recipes_From_File(in);
    }
}

RecipeBook::RecipeBook(bool choice) {
    setChoice(choice);
    m_Recipe.clear();
    std::ifstream in;
    in.open(FileName, std::ios::in);

    // Falls das File nicht geöffnet werden konnte werden Dummy Rezepte eingelesen
    if (choice == 0 || !in) {
        no_File_Recipes();
    }

    // Falls das File geöffnet werden kann werden die Rezepte aus der Datei eingelesen
    else {
        in.close();
        read_Recipes_From_File(in);
    }
    EisWuerfelRunden();
}


void RecipeBook::read_Recipes_From_File(std::ifstream &in) {
    std::string line;
    in.open(FileName, std::ios::in);

    // 1. line ist Ueberschrift - Einlesen und wegwerfen!
    getline(in, line);
    // cout << line << endl;

    while (getline(in, line)) {
        std::istringstream inputString(line);
        std::string Name;
        std::string Zutat;
        std::string tempstring;
        float Menge;
        Recipe *r1 {new Recipe};
        // Aus istringstream Name einlesen mit Komma als Trennzeichen
        getline(inputString, Name, ';');
        // Weiter einlesen bis zum naechsten Trennzeichen (Zutat)
        r1->setName(Name);
        r1->setMRecipeNumber(m_current_Number);
        m_current_Number++;
        while (getline(inputString, Zutat, ';' ) && !Zutat.empty() ) {
            if (getline(inputString, tempstring, ';')) {
                std::istringstream(tempstring) >> Menge;
            }
            r1->appendStep(Zutat, Menge);
        }
        m_Recipe.push_back(r1);
    }
    in.close();
}


void RecipeBook::no_File_Recipes() {
    CreateCaipirinha();
    CreateMargarita();
    CreateDaiquiri();
    CreatePlantersPunch();
    CreateCaipiroska();
    CreateCaipirissima();
    CreateCubanIsland();
    CreateMartiniJamesB();
}

void RecipeBook::CreateMartiniJamesB() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Martini James B");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Gin", 6);
    r1->appendStep("Wodka", 2);
    r1->appendStep("Noilly Prat", 1);
    r1->appendStep("Schuetteln", 10);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateCubanIsland() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Cuban Island");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Zitronensaft", 2);
    r1->appendStep("Cointreau", 2);
    r1->appendStep("Rum weiss", 2);
    r1->appendStep("Wodka", 2);
    r1->appendStep("Eis", 30);
    r1->appendStep("Mischen", 30);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateCaipirissima() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Caipirissima");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Limettenstuecke", 8);
    r1->appendStep("Zucker", 15);
    r1->appendStep("Stampfen", 20);
    r1->appendStep("Eis", 90);
    r1->appendStep("Rum weiss", 5);
    r1->appendStep("Mischen", 10);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateCaipiroska() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Caipiroska");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Limettenstuecke", 8);
    r1->appendStep("Zucker", 15);
    r1->appendStep("Stampfen", 20);
    r1->appendStep("Eis", 90);
    r1->appendStep("Wodka", 5);
    r1->appendStep("Mischen", 10);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreatePlantersPunch() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Planters Punch");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Zitronensaft", 2);
    r1->appendStep("Grenadine", 1);
    r1->appendStep("Orangensaft", 8);
    r1->appendStep("Rum braun", 6);
    r1->appendStep("Eis", 100);
    r1->appendStep("Mischen", 20);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateDaiquiri() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Daiquiri");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Limettensaft", 2);
    r1->appendStep("Zuckersirup", 2);
    r1->appendStep("Rum weiss", 5);
    r1->appendStep("Eis", 50);
    r1->appendStep("Mischen", 20);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateMargarita() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Margarita");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Zitronensaft", 2);
    r1->appendStep("Cointreau", 2);
    r1->appendStep("Tequilla", 4);
    r1->appendStep("Eis", 50);
    r1->appendStep("Mischen", 20);

    this->m_Recipe.push_back(r1);
}

void RecipeBook::CreateCaipirinha() {

    Recipe *r1;
    r1 = new Recipe;
    r1->setName("Caipirinha");
    r1->setMRecipeNumber(m_current_Number);
    m_current_Number++;
    r1->appendStep("Limettenstuecke", 8);
    r1->appendStep("Zucker", 15);
    r1->appendStep("Stampfen", 20);
    r1->appendStep("Eis", 30);
    r1->appendStep("Cachaca", 5);
    r1->appendStep("Eis", 60);
    r1->appendStep("Mischen", 10);

    this->m_Recipe.push_back(r1);
}

RecipeBook::~RecipeBook() {
    std::vector<int> to_delete;
    for(auto r : m_Recipe)
    {
        to_delete.push_back(r->getMRecipeNumber());
    }
    for(size_t i = 0; i < to_delete.size(); i++)
    {
        deleteRecipe(to_delete[i]);
    }
    m_Recipe.clear();
}

int RecipeBook::getNumberOfRecipes() {
    return m_Recipe.size();
}

Recipe *RecipeBook::getRecipe(int i) {
    for(auto r : m_Recipe)
    {
        if(r->getMRecipeNumber() == i)
        {
            return r;
        }
    }
    return nullptr;
}

bool RecipeBook::deleteRecipe(int i) {
    std::cout<< RED << "Recipe to be deleted:" << RESETCOLOR << std::endl;
    for(auto r : m_Recipe)
    {
        if(r->getMRecipeNumber() == i)
        {
            r->browse();
            std::cout<<std::endl;
            delete r;
            m_Recipe.erase(std::remove(m_Recipe.begin(), m_Recipe.end(), r));
            return true;
        }
    }
    return false;
}

void RecipeBook::setChoice(bool choice){
    m_choice = choice;
}

const std::list<Recipe *> &RecipeBook::getRecipeList() const {
    return m_Recipe;
}

void RecipeBook::EisWuerfelRunden() {
    for (auto r : m_Recipe)
    {
        for(int i = 0; i < r->getNoOfRecipeSteps(); i++)
        {
            if(r->getRecipeStep(i)->getZutat() == "Eis")
            {
                int rest = ((int)(r->getRecipeStep(i)->getMenge()) % 20);
                // 30 Fürs Beispiel
                // wenn rest != 0, dann addier 20 - rest (In dem Fall 10
                if(rest != 0)
                {
                    int neue_Menge = r->getRecipeStep(i)->getMenge() + (20-rest);
                    r->getRecipeStep(i)->setMenge(neue_Menge);
                }
            }
        }
    }
}
