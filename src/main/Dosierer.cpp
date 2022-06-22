//@(#) Dosierer.cpp

#include "Dosierer.h"


Dosierer::Dosierer(const float &g, const int &ze, const std::string &inhalt, Waage * wg) : InternalDevice(), m_inhalt(inhalt) {
    this->m_gramPerSecond = g;
    this->m_zeiteinheit = ze;
    this->m_Waage = wg;
    this->m_Waage->attach(this);
}

void Dosierer::update() {
    float epsilon = 0.00001;
    if (!this->m_doinIt) return;
    if (m_Waage->getDelta() + epsilon >= m_weightOfIngredient) {
        m_doinIt = false;
    }
}

void Dosierer::doIt(float gramm) {
    int polling_frequency = 40; // per second

    if (this->m_inhalt == "Eis")
    {
        polling_frequency = 1;
    }

    Gebe_Fuellstand_Aus();

    PasseGewichtAn(gramm);
    int ms_passed_total = 0;

    this->m_weightOfIngredient = gramm;
    m_Waage->tara();
    m_doinIt = true;
    std::cout << m_inhalt << " Ventil wurde geoeffnet" << std::endl;
    while (m_doinIt)
    {
        // Wir ziehen Deziliter ab.
        // Wir haben 1 Liter zu beginn. Cocktail zieht X dl ab, heißt also
        // Fuellstand -= RezeptMenge/10

        if ((ms_passed_total + m_zeiteinheit / polling_frequency) / 1000 > ms_passed_total / 1000) 
        {
            std::cout << "*" << std::flush;
        }
        m_Timer->sleep_for_milliseconds(m_zeiteinheit / polling_frequency);

        /*
         *  Durch changeWeight wird notify bei der Waage aufgerufen welche die update Funktion des Dosierers aufruft,
         *  Dadurch kann dann m_doinIt auf false gesetzt werden
         */

        m_Waage->changeWeight(m_gramPerSecond / polling_frequency);
        ms_passed_total += m_zeiteinheit / polling_frequency;
    }
    std::cout << std::endl << m_inhalt << " Ventil wurde geschlossen" << std::endl;

    Gebe_Fuellstand_Aus();
    std::cout << std::endl;
}

void Dosierer::Gebe_Fuellstand_Aus() {
    float temp = Fuellstand_Ausgabe_Niemals_Kleiner_Null();

    if(m_inhalt == "Zucker")
    {
        std::cout << "Dieser Dosierer mit dem Inhalt: " << m_inhalt << " ist noch mit: ";
        std::cout << m_FuellstandVariable * 10 << " g " << m_inhalt << " gefüllt" << std::endl;
    }
    else if(m_inhalt == "Limettenstuecke")
    {
        std::cout << "Dieser Dosierer mit dem Inhalt: " << m_inhalt << " ist noch mit: ";
        std::cout << m_FuellstandVariable << " Limettenstuecken gefüllt" << std::endl;
    }
    else
    {
        std::cout << "Dieser Dosierer mit dem Inhalt: " << m_inhalt << " ist noch mit: ";
        std::cout << m_FuellstandVariable * 10 << " g " << m_inhalt << " gefüllt" << std::endl;
    }
    m_FuellstandVariable = temp; // Damit hinterher die m_Proper Variable funktionsgemäß gesetzt werden kann
}

int Dosierer::getStueckProZeit() {
    return this->m_gramPerSecond;
}

std::string Dosierer::getName() {
    return DOSIERER_NAME;
}

void Dosierer::PasseGewichtAn(float gramm) {
    if(m_inhalt == "Eis" || m_inhalt == "Limettenstuecke" || m_inhalt == "Zucker")
    {
        m_FuellstandVariable -= gramm / 10;
    }
    else
    {
        m_FuellstandVariable -= gramm;
    }

}

float Dosierer::getMFuellstandVariableProzent() const {
    return m_FuellstandVariable;
}



void Dosierer::refill()
{
    m_FuellstandVariable = 100;
}


float Dosierer::Fuellstand_Ausgabe_Niemals_Kleiner_Null() {

    if (m_FuellstandVariable <= 0) {
        float temp = m_FuellstandVariable;
        m_FuellstandVariable = 0;
        return temp;
    }

    return m_FuellstandVariable;
}

