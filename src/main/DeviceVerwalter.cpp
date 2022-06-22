//@(#) DeviceVerwalter.cpp

#include "DeviceVerwalter.h"

DeviceVerwalter::DeviceVerwalter(VorhandeneZutaten *zv) {
    m_Entleerer = nullptr;
    m_Mixer = nullptr;
    m_Stampfer = nullptr;
    m_Schuettler = nullptr;

    setZutatenVerwalter(zv);

    m_Waage = new Waage();

    myDevices = new std::multimap<std::string, InternalDevice *>;

    getStandardDevices();

    std::string myZutat;
    for (int i = m_ZutatenVerwalter->getAnzahlVorhandeneZutaten() - 1; i >= 0; i--) {
        myZutat = m_ZutatenVerwalter->getZutat(i);
        if (myZutat == "Eis") {
            //std::cerr << "Creating a) " << myZutat << std::endl;
            myDevices->insert(std::make_pair(myZutat, new Dosierer(20, 1000, myZutat, m_Waage)));
        } else if (myZutat == "Limettenstuecke") {
            //std::cerr << "Creating b) " << myZutat << std::endl;
            myDevices->insert(std::make_pair(myZutat, new Dosierer(10, 1000, myZutat, m_Waage)));
        }
        else
            //if (myDevices->find(myZutat)== myDevices->end())
            {
            // Hier sollen ab jetzt natürlich die Zutaten auch doppelt eingefügt werden können
            //std::cerr << "Creating c) " << myZutat << std::endl;
            myDevices->insert(std::make_pair(myZutat, new Dosierer(4, 1000, myZutat, m_Waage)));
        }
    }


}

void DeviceVerwalter::getStandardDevices() {
    Get_Or_Create_Entleerer();
    Get_Or_Create_Stampfer();
    Get_Or_Create_Schuettler();
    Get_Or_Create_Mixer();
}

void DeviceVerwalter::Get_Or_Create_Mixer() {
    if(myDevices->find("Mischen") != myDevices->end())
    {
        m_Mixer = dynamic_cast<Mixer*>(myDevices->find("Schuetteln")->second);
    }
    else
    {
        m_Mixer = new Mixer();
        myDevices->insert(std::make_pair("Mischen", m_Mixer));
    }
}

void DeviceVerwalter::Get_Or_Create_Schuettler() {
    if(myDevices->find("Schuetteln") != myDevices->end())
    {
        m_Schuettler = dynamic_cast<Schuettler*>(myDevices->find("Schuetteln")->second);
    }
    else
    {
        m_Schuettler = new Schuettler();
        myDevices->insert(std::make_pair("Schuetteln", m_Schuettler));
    }
}

void DeviceVerwalter::Get_Or_Create_Stampfer() {
    if(myDevices->find("Stampfen") != myDevices->end())
    {
        m_Stampfer = dynamic_cast<Stampfer*>(myDevices->find("Stampfen")->second);
    }
    else
    {
        m_Stampfer = new Stampfer();
        myDevices->insert(std::make_pair("Stampfen", m_Stampfer));
    }
}

void DeviceVerwalter::Get_Or_Create_Entleerer() {
    if(myDevices->find("Entleeren") != myDevices->end())
    {
        m_Entleerer = dynamic_cast<Entleerer*>(myDevices->find("Entleeren")->second);
    }
    else
    {
        m_Entleerer = new Entleerer(25, 1000, m_Waage);
        myDevices->insert(std::make_pair("Entleeren", m_Entleerer));
    }
}

DeviceVerwalter::~DeviceVerwalter() {
    //for ( auto it = myDevices->begin(); it != myDevices->end(); it++  )
    while (myDevices->size()) {
        auto it = myDevices->begin();
        // std::cerr << "Deleting " << it->first << std::endl;
        delete it->second;    // delete device that is referenced
        myDevices->erase(it); // delete element from map
    }
    //std::cerr << "*********" << myDevices->size() << std::endl;
    myDevices->clear(); // just to be sure
    delete myDevices;
    delete m_Waage;
}

void DeviceVerwalter::setZutatenVerwalter(VorhandeneZutaten *zv) {
    if (!zv) throw std::string ("Invalid Pointer to a VorhandeneZutaten Object");
    m_ZutatenVerwalter = zv;
}

void DeviceVerwalter::entleeren(const float &menge) {
    m_Entleerer->doIt(menge);
}

void DeviceVerwalter::putzen(Recipe *rzpt) {
    if (!rzpt) throw std::string ("Invalid Recipe Pointer");
    for (int i = 0; i < rzpt->getNoOfRecipeSteps(); i++) {
        std::string Zutat = rzpt->getRecipeStep(i)->getZutat();
        for (auto myDevice : *myDevices) {
            if (myDevice.first == Zutat) {
                std::cout << "Device: " << myDevice.second->getName() << " für " << myDevice.first
                          << " wird jetzt geputzt" << std::endl;
                //std::cout << "Device mit der Aktion: " << myDevice.first << " wird jetzt geputzt: " << std::endl;
                myDevice.second->putzen();
            }
        }
    }
}

std::vector<InternalDevice*> DeviceVerwalter::getDevice(const std::string &zutat) {
    std::vector<InternalDevice*> devices;
    for(auto it = myDevices->begin(); it != myDevices->end(); it++)
    {
        if(it->first == zutat)
        {
            devices.push_back(it->second);
        }
    }
    if(devices.empty())
    {
        devices.clear();
        return devices;
    }
    return devices;
}


std::vector<InternalDevice *> DeviceVerwalter::getDevices(std::string zutat) {
    std::vector<InternalDevice *> devices;
    for (auto it = myDevices->find(zutat); it != myDevices->end(); it++)
    {
        if (it->first != zutat)
            return devices;
        devices.push_back(it->second);
    }

    return devices;
}

void DeviceVerwalter::ToggleEntleererProper() {
    m_Entleerer->toggleMProper();
}

float DeviceVerwalter::get_left_amount(std::string zutat) {
    auto dosierer_list = this->getDevices(zutat);
    float left_amount = 0;
    for(auto d : dosierer_list)
    {
        left_amount += dynamic_cast<Dosierer*>(d)->getMFuellstandVariableProzent();
    }
    return  left_amount;
}
