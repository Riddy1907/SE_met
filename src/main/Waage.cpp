//@(#) Waage.cpp


#include "Waage.h"

void Waage::changeWeight(float weight_Change) {
    m_weight += weight_Change;
    if (m_weight < 0)
    {
        m_weight = 0;
    }
    m_deltaweight += weight_Change;
    notify();
}

float Waage::tara() {
    return m_deltaweight = 0;
}

float Waage::getWeight() {
    return m_weight;
}

float Waage::getDelta() {
    return m_deltaweight;
}

Waage::Waage() : m_weight(0), m_deltaweight(0) {}

Waage::~Waage() {
    detach(reinterpret_cast<Observer *>(this));
}
