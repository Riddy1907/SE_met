//
// Created by MK on 11.12.20.
//


#include "gtest/gtest.h"


#define protected public
#define private public
#include "Timer.h"
#undef protected
#undef private

class TimerTest: public ::testing::Test
{
protected:
    Timer* m_Timer;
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

        m_Timer = new Timer();
        m_Timer->set_Turbo(1);

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
    }

    virtual void TearDown()
    {
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete m_Timer;
    }
};

TEST_F(TimerTest, CheckForNULLInstance)
{
    auto TimerTest = Timer::getInstance();
    bool isNull = false;
    if(TimerTest == NULL)
    {
        isNull = true;
    }
    EXPECT_FALSE(isNull);
}

TEST_F(TimerTest, CheckSetTurbo)
{
    auto booster_before = m_Timer->m_booster;

    m_Timer->set_Turbo(2);

    auto booster_after = m_Timer->m_booster;

    EXPECT_NE(booster_before, booster_after);
    booster_before += 1;
    EXPECT_EQ(booster_before, booster_after);
}

TEST_F(TimerTest, CheckTimer)
{
    m_Timer->set_Turbo(9999);
    long timer_delay_Test = 10000;
    long before_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();

    m_Timer->sleep_for_milliseconds(timer_delay_Test);

    long after_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();

    long time_diff = after_millis - before_millis;

    bool time_diff_lt_10 = false;

    if(time_diff<= 10)
    {
        time_diff_lt_10 = true;
    }

    EXPECT_TRUE(time_diff_lt_10);

}