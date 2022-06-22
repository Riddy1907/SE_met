//
// Created by MK on 26.11.20.
//

#ifndef COCKTAILPRO_FLOATCOMPARATOR_H
#define COCKTAILPRO_FLOATCOMPARATOR_H

#include <cmath>
#include <limits>


/**
 * @class floatComparator
 *
 * @brief The floatComparator is used to safely compare two float values
 *
 */
class floatComparator {
private:


public:

    /**
    * @brief compares the two float values
    * @param x - The first compare value
    * @param y - The second compare value
    * @return bool - true if the two floating point numbers are close enough to be considered equal
    */
    bool static floatCompare(float x, float y);
};


#endif //COCKTAILPRO_FLOATCOMPARATOR_H
