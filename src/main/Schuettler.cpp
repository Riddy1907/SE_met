//@(#) Schuettler.cpp


#include "Schuettler.h"

Schuettler::Schuettler() : InternalDevice() {
}

void Schuettler::doIt(float time) {
    while (time > 0) {
        m_Timer->sleep_for_milliseconds(1000);
        std::cout << "*" << std::flush;
        time--;
    }
    std::cout << std::endl;
}

std::string Schuettler::getName() {
    return SCHUETTLER_NAME;
}
