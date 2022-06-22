//@(#) InternalDevice.cpp


#include "InternalDevice.h"

//void InternalDevice::setTimer() {}

InternalDevice::InternalDevice() {
    m_Timer = Timer::getInstance();
    this->m_zeiteinheit = 0;
    this->m_doinIt = 0;
}

void InternalDevice::putzen() {
    //std::cout << "Ich putze mich..." << std::endl;
    //myTimer->sleep_for_milliseconds(500);
    //std::cout << "Ich bin fertig mit putzen!" << std::endl;
}


InternalDevice::~InternalDevice() {}

