//
// Created by MK on 08.01.21.
//
#include <limits.h>
#include <string>
#include "gtest/gtest.h"


#define protected public
#define private public

#include <DeviceVerwalter.h>
#include "CocktailZubereiter.h"
#include "Dosierer.h"
#include "VorhandeneZutaten.h"


#undef protected
#undef private

#define RED std::string("\u001b[31m")
#define RESETCOLOR std::string("\u001B[0m")


class CocktailZubereiterTest : public ::testing::Test {
protected:

    // for redirecting cout
    std::basic_streambuf<char> *orig_cout;
    std::stringstream redirected_cout;

    VorhandeneZutaten* m_ZutatenVerwalter;
    DeviceVerwalter* m_DeviceVerwalter;
    CocktailZubereiter* m_CocktailZubereiter;
    RecipeBook* m_RecipeBook;

    VorhandeneZutaten* m_ZutatenVerwalter2;
    DeviceVerwalter* m_DeviceVerwalter2;
    CocktailZubereiter* m_CocktailZubereiter2;
    RecipeBook* m_RecipeBook2;

    // for redirecting cin
    std::basic_streambuf<char> *orig_cin;
    std::stringstream redirected_cin;
    std::string input;

    std::string lastN(std::string input, int n)
    {
        int inputSize = input.size();
        return (n > 0 && inputSize > n) ? input.substr(inputSize - n) : "";
    }

    virtual void SetUp() {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());
        m_ZutatenVerwalter = new VorhandeneZutaten;
        m_DeviceVerwalter = new DeviceVerwalter(m_ZutatenVerwalter);
        m_CocktailZubereiter = new CocktailZubereiter(m_DeviceVerwalter);
        m_RecipeBook = new RecipeBook();

        m_ZutatenVerwalter2 = new VorhandeneZutaten;
        m_ZutatenVerwalter2->m_zutaten->clear();
        m_ZutatenVerwalter2->ZutatenDateiEinlesen("zutatenTest.txt");
        m_DeviceVerwalter2 = new DeviceVerwalter(m_ZutatenVerwalter2);
        m_CocktailZubereiter2 = new CocktailZubereiter(m_DeviceVerwalter2);
        m_RecipeBook2 = new RecipeBook();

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
        delete m_ZutatenVerwalter;
        delete m_DeviceVerwalter;
        delete m_CocktailZubereiter;
        delete m_RecipeBook;
        delete m_CocktailZubereiter2;
        delete m_RecipeBook2;
        delete m_DeviceVerwalter2;
        delete m_ZutatenVerwalter2;
    }
};

TEST_F(CocktailZubereiterTest, DefaultAssignmentofDeviceVerwalter) {
    EXPECT_EQ(m_CocktailZubereiter->m_DeviceVerwalter, m_DeviceVerwalter);
}

TEST_F(CocktailZubereiterTest, CocktailZubereitenRun) {
    Timer::getInstance()->set_Turbo(1000);
    Recipe* Rezept = m_RecipeBook->getRecipe(1); // Martini James B Zutat 1 Vodka
    bool return_value = m_CocktailZubereiter->cocktailZubereiten(Rezept);
    EXPECT_TRUE(return_value);
}

TEST_F(CocktailZubereiterTest, CocktailZubereitenRun_UnmixableCase) {
    Timer::getInstance()->set_Turbo(1000);
    Recipe* Rezept = m_RecipeBook->getRecipe(1); // Martini James B Zutat 1 Vodka
    Rezept->setMischbar(false);
    bool return_value = m_CocktailZubereiter->cocktailZubereiten(Rezept);
    EXPECT_TRUE(return_value);
}

TEST_F(CocktailZubereiterTest, Let_Cocktail_be_not_proper) {
    Timer::getInstance()->set_Turbo(1000);
    redirected_cin << "yes\n";
    Recipe* Rezept = m_RecipeBook->getRecipe(1);
    auto Device = m_DeviceVerwalter->getDevice("Gin");
    static_cast<Dosierer*>(Device.at(0))->m_FuellstandVariable = 0;

    bool return_value = m_CocktailZubereiter->cocktailZubereiten(Rezept);
    EXPECT_TRUE(return_value);
    EXPECT_FALSE(m_CocktailZubereiter->m_Proper);
}

TEST_F(CocktailZubereiterTest, Check_not_proper_output) {
    m_CocktailZubereiter->m_Proper = false;
    redirected_cin << "yes\n";
    //std::cout << RED << "WARNUNG!: Enter \"yes\" or \"ja\" to continue" << RESETCOLOR << std::endl;
    std::string expected = RED + "WARNUNG!: Enter \"yes\" or \"ja\" to continue" + RESETCOLOR + "\n";
    m_CocktailZubereiter->ProperlyMade();

    std::string output = lastN(redirected_cout.str(), expected.size());
    EXPECT_EQ(output, expected);
}



TEST_F(CocktailZubereiterTest, refillModus) {
    Dosierer* d = static_cast<Dosierer *>(m_CocktailZubereiter->m_DeviceVerwalter->getDevice("Gin").at(0));
    int existingAmount = d->getMFuellstandVariableProzent();
    std::vector<std::string> zutatToRefill {"Gin"};
    m_CocktailZubereiter->refillModus(zutatToRefill);
    int amountAfterRefill = d->getMFuellstandVariableProzent();
    EXPECT_TRUE(amountAfterRefill >= existingAmount);
}


TEST_F(CocktailZubereiterTest, initiateRefillPro) {
    Dosierer* d = static_cast<Dosierer *>(m_CocktailZubereiter->m_DeviceVerwalter->getDevice("Gin").at(0));
    int existingAmount = d->getMFuellstandVariableProzent();
    std::vector<std::string> zutatToRefill {"Gin"};
    m_CocktailZubereiter->initiateRefillPro(zutatToRefill);
    int amountAfterRefill = d->getMFuellstandVariableProzent();
    EXPECT_TRUE(amountAfterRefill >= existingAmount);
}


TEST_F(CocktailZubereiterTest, printVector) {
    std::vector<std::string> names {"Tom", "Jerry", "Pinky", "Brain"};
    // clean stream to get rid of any old stuff
    redirected_cout.clear();
    // redirect cout to your stream for testing (and store link to old cout)
    orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());
    // do not forget to set the stream back when you are done!!!!!!!!!!!!!!!
    // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    m_CocktailZubereiter->printVector(names);
    // we want use the stream as a string
    std::string s = redirected_cout.str();
    // Compare whatever you want to compare
    // find returns std::string::npos when string is not found
    EXPECT_TRUE(s.find("Tom - Jerry - Pinky - Brain -") != std::string::npos);
    // redirect cout back to standard cout !!!!!!!!!!!!!!!!!!!!!!!!
    std::cout.rdbuf(orig_cout);
}


//TEST_F(CocktailZubereiterTest, initStipWaiting) {
//    fd_set fdset;
//    struct timeval timeout;
//    const unsigned int stipTime = 1;
//    EXPECT_NO_THROW(m_CocktailZubereiter-> initStipWaiting( stipTime, fdset, timeout));
//}


TEST_F(CocktailZubereiterTest, Multiple_Dosierer_With_One_Empty) {
    auto devices = m_DeviceVerwalter2->getDevice("Limettenstuecke");
    auto device1 = devices.at(0);
    auto device2 = devices.at(1);

    auto dosierer1 = static_cast<Dosierer* >(device1);
    //auto dosierer2 = static_cast<Dosierer* >(device2);
    dosierer1->m_FuellstandVariable = 1;
    //dosierer2->m_FuellstandVariable = 100;
    m_RecipeBook2->CreateCaipirinha();
    auto Recipe = m_RecipeBook2->getRecipe(2);

    m_CocktailZubereiter2->executeRecipe(Recipe, true);
    EXPECT_TRUE(m_CocktailZubereiter2->m_Proper);
}


TEST_F(CocktailZubereiterTest, Multiple_Dosierer_With_Both_Empty)
{
    auto devices = m_DeviceVerwalter2->getDevice("Limettenstuecke");
    auto device1 = devices.at(0);
    auto device2 = devices.at(1);

    auto dosierer = static_cast<Dosierer* >(device1);
    auto dosierer2 = static_cast<Dosierer* >(device2);
    dosierer->m_FuellstandVariable = 1;
    dosierer2->m_FuellstandVariable = 1;
    m_RecipeBook2->CreateCaipirinha();
    auto Recipe = m_RecipeBook2->getRecipe(2);

    m_CocktailZubereiter2->executeRecipe(Recipe, true);
    EXPECT_FALSE(m_CocktailZubereiter2->m_Proper);
}

TEST_F(CocktailZubereiterTest, IsStringYesTest)
{
    EXPECT_TRUE(m_CocktailZubereiter->isStringYes("y"));
    EXPECT_TRUE(m_CocktailZubereiter->isStringYes("yes"));
    EXPECT_TRUE(m_CocktailZubereiter->isStringYes("ja"));
    EXPECT_TRUE(m_CocktailZubereiter->isStringYes("j"));
    EXPECT_FALSE(m_CocktailZubereiter->isStringYes("n"));
}

TEST_F(CocktailZubereiterTest, ProperlyMadeTest)
{
    m_CocktailZubereiter->m_Proper = false;
    redirected_cin << "yes";
    m_CocktailZubereiter->ProperlyMade();
    // Hier kann man eigentlich nur testen, dass es hier nicht in eine Endlosschleife gerät, daher hier der Aufruf
}






