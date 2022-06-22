//
// Created by Marwan Alkateb on 11.12.20.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"

#define protected public
#define private public

#include "DeviceVerwalter.h"
#include "MischbaresRezeptbuch.h"
#include "Mixer.h"

#undef protected
#undef private


class DeviceVerwalterTest : public ::testing::Test {
protected:

    DeviceVerwalter *deviceVerwalter;
    VorhandeneZutaten *vorhandeneZutaten;
    MischbaresRezeptbuch *m1;
    Recipe *recipePtr;

    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;
    std::string input;

    virtual void SetUp() {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());


        vorhandeneZutaten = new VorhandeneZutaten();
        deviceVerwalter = new DeviceVerwalter(vorhandeneZutaten);
        m1 = new MischbaresRezeptbuch();
        m1->setZutatenVerwalter(vorhandeneZutaten);
        recipePtr = m1->getRecipe(1);   // 1: is the first cocktail available


        // if you need to redirect cin
        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    }

    virtual void TearDown() {
        // Code here will be called immediately after each test
        // (right before the destructor).
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete deviceVerwalter;
        delete vorhandeneZutaten;
        delete m1;


    }

};


/**
 * @brief we test here the expected number of used Devices which is 17
 */
TEST_F(DeviceVerwalterTest, createDevices) {
    EXPECT_EQ(21, deviceVerwalter->myDevices->size());
}


/**
 * @brief we make sure function setZutatenVerwalter(vorhandeneZutaten)
 * really delivers available ingredients to devices Manager
 */
TEST_F(DeviceVerwalterTest, setZutatenVerwalter) {
    deviceVerwalter->setZutatenVerwalter(vorhandeneZutaten);
    EXPECT_EQ(deviceVerwalter->m_ZutatenVerwalter, vorhandeneZutaten);
}


TEST_F(DeviceVerwalterTest, entleeren) {
    EXPECT_NO_THROW(deviceVerwalter->entleeren(0));
}


TEST_F(DeviceVerwalterTest, putzen) {
    EXPECT_NO_THROW(deviceVerwalter->putzen(recipePtr));
}


TEST_F(DeviceVerwalterTest, getDevice) {
    EXPECT_NO_THROW(deviceVerwalter->getDevice(vorhandeneZutaten->getZutat(0)));

    EXPECT_TRUE(deviceVerwalter->getDevice("some stupid Zutat").empty());
}

TEST_F(DeviceVerwalterTest, Get_Or_Create_Mixer) {
    deviceVerwalter->m_Mixer = new Mixer();
    deviceVerwalter->myDevices->insert(std::make_pair("Mischen", deviceVerwalter->m_Mixer));
    EXPECT_NO_THROW( deviceVerwalter->Get_Or_Create_Mixer() );
}

TEST_F(DeviceVerwalterTest, Get_Or_Create_Schuettler) {
    deviceVerwalter->m_Schuettler = new Schuettler();
    deviceVerwalter->myDevices->insert(std::make_pair("Schuetteln", deviceVerwalter->m_Schuettler));
    EXPECT_NO_THROW( deviceVerwalter->Get_Or_Create_Schuettler() );
}

TEST_F(DeviceVerwalterTest, Get_Or_Create_Stampfer) {
    deviceVerwalter->m_Stampfer = new Stampfer();
    deviceVerwalter->myDevices->insert(std::make_pair("Stampfen", deviceVerwalter->m_Stampfer));
    EXPECT_NO_THROW( deviceVerwalter->Get_Or_Create_Stampfer() );
}

TEST_F(DeviceVerwalterTest, Get_Or_Create_Entleerer) {
    deviceVerwalter->m_Entleerer = new Entleerer(25, 1000, deviceVerwalter->m_Waage);
    deviceVerwalter->myDevices->insert(std::make_pair("Entleeren", deviceVerwalter->m_Entleerer));
    EXPECT_NO_THROW( deviceVerwalter->Get_Or_Create_Entleerer() );
}

