//
// Created by MK on 26.11.20.
//

#include "floatComparator.h"


bool floatComparator::floatCompare(float x, float y)
{
    return std::fabs(x - y) <= std::numeric_limits<float>::epsilon();
}