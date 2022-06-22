//@(#) Mixer.cpp

#include "Mixer.h"

Mixer::Mixer() : InternalDevice(){}

void Mixer::doIt(float time) {
  while (isNotZero(time)) {
    m_Timer->sleep_for_milliseconds(1000);
    std::cout << "*" << std::flush;
    time--;
  }
  std::cout << std::endl;
}

bool Mixer::isNotZero(float time) {
    return !(floatComparator::floatCompare(time, 0));
}

std::string Mixer::getName() {
    return MIXER_NAME;
}


