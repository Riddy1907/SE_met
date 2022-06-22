//
// Created by levin on 07.12.2020.
//
#include "gtest/gtest.h"

#define protected public
#define private public
#include "Recipe.h"
#undef protected
#undef private

class RecipeTest : public ::testing::Test {
protected:
    Recipe* r;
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
        r = new Recipe();
        // you never know what the constructor is really doing
        // so make the list empty and fill it yourself!

        r->m_RecipeStep.clear();

        r->setName("RecipeTestName");

        RecipeStep* r1;

        r1 = new RecipeStep;
        r1->setZutat("Zitronensaft");
        r1->setMenge(2);
        r->m_RecipeStep.push_back(r1);

        r1 = new RecipeStep;
        r1->setZutat("Limettenstuecke");
        r1->setMenge(8);
        r->m_RecipeStep.push_back(r1);
        // if you need to redirect cin
        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    }

    virtual void TearDown() {
        // Code here will be called immediately after each test
        // (right before the destructor).
        delete r;
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
    }
};

TEST_F(RecipeTest,getNumberOfRecipeStepsReturnsValueOfAttribute){
    int noOfRecipeSteps=r->m_RecipeStep.size();
    EXPECT_EQ(noOfRecipeSteps,r->getNoOfRecipeSteps());
}

TEST_F(RecipeTest,getRecipeStepReturnsCorrectRecipeStep){
    RecipeStep* rez;
    rez = r->getRecipeStep(0);
    EXPECT_EQ(rez->getZutat(),"Zitronensaft");
    EXPECT_EQ(rez->getMenge(), 2);

    rez = r->getRecipeStep(1);
    EXPECT_EQ(rez->getZutat(),"Limettenstuecke");
    EXPECT_EQ(rez->getMenge(), 8);
}

TEST_F(RecipeTest,getNameReturnsCorrectName) {
    std::string testName = r->getName();
    EXPECT_EQ(testName, "RecipeTestName");
}

TEST_F(RecipeTest,setNameSetsCorrectNameValue) {
    std::string testName = r->getName();
    EXPECT_EQ(testName, "RecipeTestName");
    r->setName("ChangedRecipeTestName");

    testName = r->getName();
    EXPECT_EQ(testName, "ChangedRecipeTestName");
}

TEST_F(RecipeTest,checkIfAppendStepAppendsTheCorrectStep){

    std::string zutatTest = "Rum weiss";
    int mengeTest = 1;
    r->appendStep(zutatTest, mengeTest);

    RecipeStep* res = r->getRecipeStep(2);

    EXPECT_EQ(res->getZutat(), "Rum weiss");
    EXPECT_EQ(res->getMenge(), 1);
}