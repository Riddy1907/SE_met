//
// Created by MK on 10.12.20.
//

#include "gtest/gtest.h"


#define protected public
#define private public
#include "Waage.h"
#undef protected
#undef private

class WaageTest: public ::testing::Test
{
protected:
    Waage* m_Waage ;
    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;
    std::string input;

    virtual void SetUp()
    {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());

        m_Waage = new Waage();

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
    }

    virtual void TearDown()
    {
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete m_Waage;
    }
};

TEST_F(WaageTest, ZeroAtStart)
{
    // To test if both values are set to 0 after start
    int deltaAtStart = m_Waage->getDelta();
    int weightAtStart = m_Waage->getWeight();
    EXPECT_EQ(weightAtStart, 0);
    EXPECT_EQ(deltaAtStart, 0);
}

TEST_F(WaageTest, WeightAdd)
{
    int toAdd = 32;
    int weightAtStart = m_Waage->getWeight();

    m_Waage->changeWeight(toAdd);

    int weightAfter = m_Waage->getWeight();

    EXPECT_LT(weightAtStart, weightAfter);


    EXPECT_EQ(weightAtStart+32, weightAfter);

}

TEST_F(WaageTest, DeltaAdd)
{
    int toAdd = 32;

    int deltaAtStart = m_Waage->getDelta();

    m_Waage->changeWeight(toAdd);

    int deltaAfter = m_Waage->getDelta();

    EXPECT_LT(deltaAtStart, deltaAfter);
    EXPECT_EQ(deltaAtStart+32, deltaAfter);
}

TEST_F(WaageTest, WeightSubstract)
{
    int toAdd = -32;

    int deltaAtStart = m_Waage->getDelta();
    int weightAtStart = m_Waage->getWeight();

    m_Waage->changeWeight(toAdd);

    int deltaAfter = m_Waage->getDelta();
    int weightAfter = m_Waage->getWeight();

    EXPECT_EQ(deltaAtStart-32, deltaAfter);
    EXPECT_EQ(weightAtStart, weightAfter);
}

TEST_F(WaageTest, DeltaSubstract)
{
    int toAdd = -32;

    int deltaAtStart = m_Waage->getDelta();

    m_Waage->changeWeight(toAdd);

    int deltaAfter = m_Waage->getDelta();

    EXPECT_EQ(deltaAtStart-32, deltaAfter);
}

TEST_F(WaageTest, Tara){
    int weightToAdd = 32;

    //EXPECT_EQ(weight, 0);

    m_Waage->changeWeight(weightToAdd);
    int delta_before = m_Waage->getDelta();

    m_Waage->tara();

    int delta_after = m_Waage->getDelta();

    EXPECT_NE(delta_after, delta_before);
    EXPECT_EQ(delta_after, 0);


    //EXPECT_EQ(weight, weightToAdd);

}
