//
// Created by levin on 10.12.2020.
//

#include "gtest/gtest.h"

#define protected public
#define private public
#include "Schuettler.h"
#undef protected
#undef private


class SchuettlerTest : public ::testing::Test {
protected:


    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;
    std::string input;


    Schuettler* s;

    virtual void SetUp() {

        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());

        s = new Schuettler();
        // you never know what the constructor is really doing
        // so make the list empty and fill it yourself!

        s->m_Timer = Timer::getInstance();
        s->m_zeiteinheit = 0;
        s->m_doinIt = 0;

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
        delete s;
    }
};


TEST_F(SchuettlerTest,getNameReturnsCorrectName){
    EXPECT_EQ(s->getName(), "Schuettler");
}


TEST_F(SchuettlerTest, sameInstanceOfTimer)
{
    Schuettler * schuettler2= new Schuettler();
    EXPECT_EQ(schuettler2->m_Timer, s->m_Timer);
    delete schuettler2;
}


TEST_F(SchuettlerTest, callOnDoIt) {

    int testTime=1;

    int time_start, time_end, x;
    time_start = time(NULL);
    s->doIt(testTime);
    time_end = time(NULL);
    x =time_end-time_start;
    EXPECT_EQ(1,testTime);
    EXPECT_LE(x,testTime+1);
}


