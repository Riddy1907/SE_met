//
// Created by levin on 07.12.2020.
//

#include <limits.h>
#include "gtest/gtest.h"

#define protected public
#define private public
#include "RecipeStep.h"
#undef protected
#undef private

class RecipeStepTest : public ::testing::Test {
protected:
    RecipeStep* rs;

    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;


    virtual void SetUp() {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf()); // redirect cout to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!

        rs = new RecipeStep();
        // you never know what the constructor is really doing
        // so make the list empty and fill it yourself!

        std::string zutat = "Vodka";
        int menge = 1;

        rs->setZutat(zutat);
        rs->setMenge(menge);


        // if you need to redirect cin
        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!

    }

    virtual void TearDown() {
        // Code here will be called immediately after each test
        // (right before the destructor).
        delete rs;
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
    }
};

TEST_F(RecipeStepTest, getZutatReturnsTheCorrectZutat){
    std::string zutatTest = rs->getZutat();
    EXPECT_EQ(zutatTest, "Vodka");
}

TEST_F(RecipeStepTest, getMengeReturnsTheCorrectMengeValue){
    int mengeTest = rs->getMenge();
    EXPECT_EQ(mengeTest, 1);
}

TEST_F(RecipeStepTest, setZutatSetsZutatToCorrectValue){
    std::string zutatTest = rs->getZutat();
    EXPECT_EQ(zutatTest, "Vodka");

    rs->setZutat("Zitronensaft");
    zutatTest = rs->getZutat();
    EXPECT_EQ(zutatTest, "Zitronensaft");
}

TEST_F(RecipeStepTest, setMengeSetsMengeToCorrectValue){
    int mengeTest = rs->getMenge();
    EXPECT_EQ(mengeTest, 1);

    rs->setMenge(4);
    mengeTest = rs->getMenge();
    EXPECT_EQ(mengeTest, 4);
}
