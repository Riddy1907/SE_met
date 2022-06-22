//@(#) Entleerer.cpp

//hier hat Levin kommentiert

#include "Entleerer.h"


Entleerer::Entleerer(float GrammProZeiteinheit, int dosierzeitInMS, Waage * myWaage) : InternalDevice() {
    this->m_grammProSekunde = GrammProZeiteinheit;
    this->m_zeiteinheit = dosierzeitInMS;
    this->m_Waage = myWaage;
    this->m_Waage->attach(this);
    this->m_value = 0;
}


Entleerer::~Entleerer(){

}


void Entleerer::update() {
    if (!this->m_doinIt) return;
    if (m_Waage->getWeight() <= this->m_value)              // not tested
        m_doinIt = false;                                   // not tested
}


void Entleerer::doIt(float value) {
    if(m_Proper)
    {
        std::cout << "Ihr Cocktail hat ein Gesamtgewicht von " << m_Waage->getWeight() << "g\n";
        std::cout << "Entleervorgang wird begonnen...\n";
        this->m_value = value;
        m_doinIt = true;
        while (m_doinIt )
        {
            m_Timer->sleep_for_milliseconds(1000);
            m_Waage->changeWeight(-m_grammProSekunde);
            std::cout << "*" << std::flush;
        }
        std::cout << "\nEntleervorgang wurde beendet, bitte entnehmen Sie ihren Cocktail!\n\n";
    }
    else
    {
        //std::cout << "Ihr Cocktail hat ein Gesamtgewicht von " << m_Waage->getWeight() << "g\n";
        std::cout << "Entleervorgang wird begonnen...\n";
        this->m_value = value;
        m_doinIt = true;
        while (m_doinIt )
        {
            m_Timer->sleep_for_milliseconds(1000);
            m_Waage->changeWeight(-m_grammProSekunde);
            std::cout << "*" << std::flush;
        }
        std::cout << "\nEntleervorgang wurde beendet.\n\n";
    }

}


bool Entleerer::isNotZero(float weight) {
    return ! (floatComparator::floatCompare(weight, 0));
}


std::string Entleerer::getName() {
    return ENTLEERER_NAME;
}

void Entleerer::toggleMProper() {
    if(m_Proper)
    {
        m_Proper = false;
    }
    else
    {
        m_Proper = true;
    }

}


