//@(#) CocktailZubereiter.cpp

#include "CocktailZubereiter.h"

#define RED std::string("\u001b[31m")
#define YELLOW std::string("\u001b[33;01m")
#define RESETCOLOR std::string("\u001B[0m")

#include <sys/time.h>
#include <string>

CocktailZubereiter::CocktailZubereiter(DeviceVerwalter *dv) {
    m_DeviceVerwalter = dv;
}


bool CocktailZubereiter::cocktailZubereiten(Recipe *rzpt) {
    m_Proper = true;
    std::cout << "Hallo, ich bin der CocktailZubereiter!" << std::endl
              << "Ich habe Ihre Bestellung: " << rzpt->getName() << " erhalten." << std::endl
              << "Jetzt geht es los!\n" << std::endl;

    if (!rzpt->isMischbar()) {
        bool status;
        std::vector<std::string> zutatenToRefill;
        status = checkZutatenStatus(zutatenToRefill, rzpt);
        if (!status) {
            refillModus(zutatenToRefill);
        }
    } else {
        executeRecipe(rzpt);
    }
    return true;
}


void CocktailZubereiter::executeRecipe(Recipe *rzpt, bool Testing) {
    for (int i = 0; i < rzpt->getNoOfRecipeSteps(); i++) {
        RecipeStep *schritt = rzpt->getRecipeStep(i);
        std::string zutat = schritt->getZutat();
        float menge = schritt->getMenge();
        std::cout << "Rezeptschritt: " << zutat << ", " << menge << std::endl;

        std::vector<InternalDevice*> available_Dosierer =  m_DeviceVerwalter->getDevice(zutat);

        int stckProZeit = GetStueckProZeit(zutat);

        bool step_worked;
        step_worked = DoRecipeStep(menge, available_Dosierer, stckProZeit);
        if(!step_worked)
        {
            m_Proper = false;
            if(Testing)
            {
                return;
            }
            ProperlyMade();
            ProperEntleeren();
            m_DeviceVerwalter->putzen(rzpt);
            return;
        }
    }
    ProperEntleeren();
    m_DeviceVerwalter->putzen(rzpt);
}

bool CocktailZubereiter::DoRecipeStep(float menge,
                                      const std::vector<InternalDevice *> &available_Dosierer, int stckProZeit) {
    if(available_Dosierer[0]->getName() == "Dosierer")
    {
        return DosiererStep(menge, available_Dosierer, stckProZeit);
    }
    else
    {
        return DeviceStep(menge, available_Dosierer);
    }

}

bool CocktailZubereiter::DeviceStep(float menge, const std::vector<InternalDevice *> &available_Devices ) const {
    // This at 0 is possible because there will always be only one device of this type
    available_Devices.at(0)->doIt(menge);
    return true;
}

bool CocktailZubereiter::DosiererStep(float menge,
                                      const std::vector<InternalDevice *> &available_Dosierer, int stckProZeit) {
    float uebrige_Menge = menge;
    for(auto Dosi : available_Dosierer)
    {
        float FuellstandDosierer = dynamic_cast<Dosierer*>(Dosi)->getMFuellstandVariableProzent();
        uebrige_Menge -= FuellstandDosierer;
        if(uebrige_Menge<= 0)
        {
            Dosi->doIt(menge * stckProZeit);
            return true;
        }
        else
        {
            Dosi->doIt(FuellstandDosierer * stckProZeit);
        }
    }
    return false;

}

int CocktailZubereiter::GetStueckProZeit(const std::string &zutat) {
    int stckProZeit = 1;
    if (zutat == "Limettenstuecke") {
        stckProZeit = (dynamic_cast<Dosierer * > (m_DeviceVerwalter->getDevice(zutat).at(0)))->getStueckProZeit();
    }
    return stckProZeit;
}

void CocktailZubereiter::ProperEntleeren() {
    if(!m_Proper)
    {
        m_DeviceVerwalter->ToggleEntleererProper();
        m_DeviceVerwalter->entleeren(0);
        m_DeviceVerwalter->ToggleEntleererProper();
    } else
    {
        m_DeviceVerwalter->entleeren(0);
    }
}

bool CocktailZubereiter::checkZutatenStatus(std::vector<std::string> &zutatenNeedToRefill, Recipe *rzpt) const {
    bool statusOk = true;
    for (int i = 0; i < rzpt->getNoOfRecipeSteps(); i++) {
        RecipeStep *step = rzpt->getRecipeStep(i);
        std::string stepName = step->getZutat();
        float neededAmount = step->getMenge();

        bool enoughQuantity = enoughInDosiererFor(stepName, neededAmount);

        std::set<std::string> stepsToIgnore{"Stampfen", "Mischen", "Schuetteln"};

        if (stepsToIgnore.find(stepName) == stepsToIgnore.end() && !enoughQuantity) {
            statusOk = false;
            zutatenNeedToRefill.push_back(stepName);
        }
    }
    return statusOk;
}


bool CocktailZubereiter::enoughInDosiererFor(const std::string &stepName, float &neededStepAmount) const {
    float availableStepAmount = 0;  // In Percent
    for (InternalDevice *iDevice : m_DeviceVerwalter->getDevices(stepName)) {
        Dosierer *dosierer = static_cast<Dosierer *> (iDevice);
        availableStepAmount += dosierer->getMFuellstandVariableProzent();
    }
    return availableStepAmount >= neededStepAmount;
}

void CocktailZubereiter::printVector (std::vector<std::string> &stringVector)
{
    for (unsigned int i = 0; i < stringVector.size(); i++) {
        std::cout << stringVector[i] << " - ";
    }
}


//int CocktailZubereiter::initStipWaiting(unsigned int waitTime, fd_set& fdset, struct timeval& timeout){
//        timeout.tv_sec = waitTime;
//        timeout.tv_usec = 0;
//        FD_ZERO(&fdset);
//        FD_SET(0, &fdset);
//        int rc = select(1, &fdset, NULL, NULL, &timeout);
//        if (rc == -1)
//        {
//            throw std::string {"ERROR FROM DARWIN ALIAS SELECT"};
//        }
//        return rc;
//}


void CocktailZubereiter::refillModus(std::vector<std::string> &zutatenToRefill) {
//    fd_set fdset;
//    struct timeval timeout;
//    const unsigned int stipTime = 6;
//    std::string choice = "";

//  std::cout << YELLOW + "\nUm den Cocktail zuzubereiten füllen Sie bitte folgende Zutaten nach:\n " << RESETCOLOR;
    std::cout << YELLOW + "\nFolgende Fehlende werden nachgefüllt: \n " << RESETCOLOR;
    printVector (zutatenToRefill);
    std::cout<<std::endl;

//    std::cout << "\nMöchten Sie die fehlenden Zutaten nachfüllen?\n";
//    std::cout << YELLOW + "Achtung! In " +std::to_string(stipTime)+ " Sek werden leere Dosierer Automatisch nachgefüllt\n" + RESETCOLOR;
//    std::cout << "ja/nein ?" << std::endl;
//    int rc = initStipWaiting( stipTime, fdset, timeout);

//    // Time out Case - Tests Relevant
//    if (rc == 0) {
//        std::cout << YELLOW << " - Time Out -" << RESETCOLOR << std::endl;
        initiateRefillPro(zutatenToRefill);
//    }
//
//    // Input Case
//    else if (FD_ISSET(0, &fdset)) {
//        std::cin.ignore();
//        std::getline(std::cin, choice);
//        if (choice == "ja") {
//            initiateRefillPro(zutatenToRefill);
//        } else {
//            std::cout << RED + "Cocktail kann nicht zubereitet werden - Zutaten Fehlen!" + RESETCOLOR + "\n\n";
//        }
//    }
}


void CocktailZubereiter::initiateRefillPro(std::vector<std::string> &zutatenToRefill) {
    for (unsigned int i = 0; i < zutatenToRefill.size();) {
        for (InternalDevice *iDevice : m_DeviceVerwalter->getDevices(zutatenToRefill[i])) {
            static_cast<Dosierer *> (iDevice)->refill();
        }
        zutatenToRefill.erase(zutatenToRefill.begin());
    }
    std::cout << "INFO: Der Cocktail ist wieder verfügbar\n -> Bitte Cocktail nochmal auswählen\n\n";
}



void CocktailZubereiter::ProperlyMade() {
    if (!m_Proper) {
        std::string input;
        while (true) {
            std::cout << RED << "WARNUNG!: Während der Herstellung dieses Cocktails ist eine Ressource ausgegangen"
                      << RESETCOLOR << std::endl;
            std::cout << RED << "WARNUNG!: Es wird empfohlen den Cocktail wegzuschütten" << RESETCOLOR << std::endl;
            std::cout << RED << "WARNUNG!: Enter \"yes\" or \"ja\" to continue" << RESETCOLOR << std::endl;
            std::cin >> input;
            std::transform(input.begin(), input.end(), input.begin(), ::tolower);
            if (isStringYes(input)) {
                return;

            }
        }


    }
}

bool CocktailZubereiter::isStringYes(const std::string &input) const
{
    return input == "yes" || input == "y" || input == "ja" || input == "j";
}



