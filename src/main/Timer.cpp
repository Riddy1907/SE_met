//@(#) Timer.cpp


#include "Timer.h"

void Timer::set_Turbo(int turbo) {
    this->m_booster = turbo;
}

Timer::~Timer() {

}

Timer *Timer::getInstance() {
    static Timer theTimer;
    return &theTimer;
}

void Timer::sleep_for_milliseconds(long delay_in_ms) {
    // if netbeans does not recognize system_clock you have to set the project properties to C++11:
    // Project-Properties->Code Assistance -> C++ (and C). Seit it to C++!
    // To improve compatibility between Linux and Windows this implementation
    // is using busy wait (and avoids threads)! On purpose...
    long now_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();
    long limit = now_millis + (delay_in_ms / m_booster);

    while (limit > now_millis) {

        now_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();;
    }
}