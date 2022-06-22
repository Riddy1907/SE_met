//
// Created by Marwan Alkateb on 11.12.20.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"


#define protected public
#define private public
#include "Entleerer.h"
#undef protected
#undef private

class EntleererTest: public ::testing::Test
{
protected:
    Waage* wg;
    Entleerer *en;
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
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf()); // redirect cout to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
        wg = new Waage();
        en= new Entleerer(10,1,wg);

        // if you need to redirect cin
        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    }
    virtual void TearDown()
    {
        // Code here will be called immediately after each test
        // (right before the destructor).
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete wg;
        delete en;
    }
};


/**
 * @brief update() & doIt(int) are a simple composition of foreign functions
 *  so we test each & every one of these functional components using exceptions
 *  to guarantee the expected performance
 */


TEST_F(EntleererTest,EntleererDestructor)
{
    EXPECT_NO_THROW(en->update());
    EXPECT_NO_THROW(en->doIt(1));
    EXPECT_NO_THROW(en->putzen());
}


TEST_F(EntleererTest, isNotZero)
{
    EXPECT_EQ(en->isNotZero(0), false);
    EXPECT_NE(en->isNotZero(1), false);
}

TEST_F(EntleererTest, getName) {
    EXPECT_EQ(ENTLEERER_NAME,en->getName());
}


