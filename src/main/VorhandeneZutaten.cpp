//@(#) VorhandeneZutaten.cpp

#include "VorhandeneZutaten.h"

#define BLACK std::string("\u001b[30;1m")
#define RESETCOLOR std::string("\u001B[0m")
#define LINE std::cout << BLACK << std::string (75,'-') << RESETCOLOR << std::endl;


VorhandeneZutaten::VorhandeneZutaten(void) {
    this->m_zutaten = new std::vector<std::string>;
    lesen();
    this->m_anzahlDosierer = m_zutaten->size();
}

VorhandeneZutaten::~VorhandeneZutaten(void) {
   delete this->m_zutaten;
}



void VorhandeneZutaten::ZutatenDateiEinlesen(const std::string &myfile) {
    std::ifstream in;

    m_FileName = myfile;

    in.open(m_FileName.c_str(), std::ios::in); // c_str wandelt den String in char[]
    // das braucht fstream

    CanFileBeOpened(in);

    std::cout << "Oeffne Zutatendatei " << m_FileName << std::endl;

    std::string zeile;
    while (getline(in, zeile)) {
        zeile = WindowsLinuxStringCompability(zeile);
        safeAddZutat(zeile);
    }
    in.close();
}

std::string &VorhandeneZutaten::WindowsLinuxStringCompability(std::string &zeile) const
{
    // Cut trailing \r - to make Linux or Windows Files equal
    if (zeile.size() && zeile[zeile.size() - 1] == '\r') {
        zeile = zeile.substr(0, zeile.size() - 1);
    }
    return zeile;
}

void VorhandeneZutaten::safeAddZutat(const std::string &zeile) {
    if(!zeile.empty())
    {
        m_zutaten->push_back(zeile);
    }
}

void VorhandeneZutaten::CanFileBeOpened(const std::ifstream &in) const {
    if (!in) {// File konnte nicht geoeffnet werden
        std::string my_exception = "File not found: " + m_FileName;
        std::cout << my_exception << std::endl;

        throw my_exception;
    }
}

void VorhandeneZutaten::lesen(bool DEBUG) {
  // int einlesen(list<string>* m_zutaten, std::string FileName)
  // Stream anlegen

  if (DEBUG) {
    m_zutaten->push_back("Limettenstuecke");
    m_zutaten->push_back("Zucker");
    m_zutaten->push_back("Cointreau");
    m_zutaten->push_back("Eis");
    m_zutaten->push_back("Wodka");
    m_zutaten->push_back("Rum weiss");
    m_zutaten->push_back("Zitronensaft");
    m_zutaten->push_back("Grenadine");
    //    m_zutaten->push_back("Limettensaft");
    //    m_zutaten->push_back("Tequilla");
    //    m_zutaten->push_back("Gin");
    //    m_zutaten->push_back("Noilly Prat");
    }
    else {
        ZutatenDateiEinlesen();
    }

    browse();

    m_zutaten->push_back("Mischen");
    m_zutaten->push_back("Stampfen");
    m_zutaten->push_back("Entleeren");
    m_zutaten->push_back("Schuetteln");
}

void VorhandeneZutaten::browse() {
    std::cout << "*********** Verfuegbare Einheiten bzw. Zutaten: ***********" << std::endl;
    for (std::string zutat : *m_zutaten) {
        std::cout << zutat << std::endl;
    }
    LINE
}

std::string VorhandeneZutaten::getZutat(int i) {
    return m_zutaten->at(i);
}

int VorhandeneZutaten::getAnzahlVorhandeneZutaten() {
    return m_zutaten->size();
}


