//@(#) Stampfer.cpp


#include "Stampfer.h"

Stampfer::Stampfer() : InternalDevice() {
}

void Stampfer::doIt(float time) {
    while (time > 0) {
        m_Timer->sleep_for_milliseconds(1000);
        std::cout << "*" << std::flush;
        time--;
    }
    std::cout << std::endl;
}

std::string Stampfer::getName() {
    return STAMPFER_NAME;
}
