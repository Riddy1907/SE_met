//@(#) Timer.h

#ifndef TIMER_H_H
#define TIMER_H_H

#include <chrono>
using namespace std::chrono;
#include <iostream>

/**
 *
 *  @class Timer
 *
 *  @brief This class is used to create a timer object.
 *
 *	This class is written as a Singleton Pattern and can be used to sleep for a specific amount of milliseconds
 *
 */
class Timer {
 public:
	
	/**
 	* @brief This function will set a new turbo m_value
	* @param [in] turbo - this int will be set as the new turbo m_value.
 	*
	*	the turbo m_value is used to shorten the sleep_for_milliseconds funciton.
 	*/
    void set_Turbo(int turbo);
	
    /**
   	* @brief This function is used to return a timer instance
  	* @return a usable Timer instance
  	*
  	*	This function is used to return a timer instance. (see the Singleton Pattern)
   	*/
    static Timer * getInstance();
	
	/**
   	* @brief This function is used to let the system sleep
  	* @param [in] delay_in_ms - a delay in milliseconds
  	*
  	*	This function is used to put the system to sleep for the amount of milliseconds specified on call.
   	*/
  	void sleep_for_milliseconds(long delay_in_ms);

 private:
	
	/**
 	* This integer will hold the m_booster variable, used to shorten the amount of time the system sleeps when calling sleep_for_milliseconds
 	*
 	*/
    int m_booster;
	
	/**
 	* This is the private standard constructor needed for the singleton pattern. (see the Singleton Pattern)
 	*
 	*/
    Timer() : m_booster(1) { };
	
	/**
 	* This is the private standard destructor needed for the singleton pattern. (see the Singleton Pattern)
 	*
 	*/
    ~Timer();
	
	/**
 	* This is the private copy constructor needed for the singleton pattern. (see the Singleton Pattern)
 	*
 	*/
    Timer(Timer const&);
    
    // Don't Implement
    void operator=(Timer const&);     // Don't Implement
};

#endif
