//
// Created by Marwan Alkateb on 10.12.20.
//

#include "gtest/gtest.h"

#define protected public
#define private public
#include "Mixer.h"
#undef protected
#undef private

/**
 * @brief class T also Timer hat lediglich den Zweck Test-Klassen auf die Laufzeit zu testen
 */

class T
{
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> m_startTimePoint;

public:
    //we're gonna rely on chrono for timer object
    T()
    {
        //this piece of code gets the current time
        m_startTimePoint = std::chrono::high_resolution_clock::now();
    }

    ~T(){
        stop();
    }

    void stop(){
        auto endTimePoint = std::chrono::high_resolution_clock::now();
        auto start = std::chrono::time_point_cast<std::chrono::microseconds>(m_startTimePoint).time_since_epoch().count();
        auto end = std::chrono::time_point_cast<std::chrono::microseconds>(endTimePoint).time_since_epoch().count();
        auto duration = end - start;

        double ms = duration * 0.001;
        EXPECT_TRUE(false) << duration << "us (" << ms << "ms)\n";
    }

};


class MixerTest: public ::testing::Test
{
protected:
    Mixer* m_Mixer;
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

        m_Mixer = new Mixer();

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
    }

    virtual void TearDown()
    {
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete m_Mixer;
    }
};

TEST_F(MixerTest, TestIsNotZero)
{
    float f = 1.0;
    bool expect_true = m_Mixer->isNotZero(f);
    f--;
    bool expect_false = m_Mixer->isNotZero(f);
    EXPECT_TRUE(expect_true);
    EXPECT_FALSE(expect_false);
}

TEST_F(MixerTest, TestGetName)
{
    std::string MixersName = m_Mixer->getName();
    std::string expected_MixersName = "Mixer";
    EXPECT_EQ(expected_MixersName, MixersName);
}

TEST_F(MixerTest, TestdoIt)
{
    //T();
    m_Mixer->m_Timer->set_Turbo(100000);
    long before_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();

    m_Mixer->doIt(10000);

    long after_millis = time_point_cast<milliseconds>(system_clock::now()).time_since_epoch().count();

    long time_diff = after_millis - before_millis;

    bool time_diff_lt_10 = false;

    if(time_diff <= 10)
    {
        time_diff_lt_10 = true;
    }

    EXPECT_TRUE(time_diff_lt_10);
    EXPECT_NE(after_millis, 0);
    EXPECT_NE(before_millis, 0);
    //T t; t.stop();
}



/*
TEST_F(MixerTest, checkTime) {
    T();              // testing
    Timer::getInstance()->set_Turbo(1000);
    int time_start, time_end, x, y;
    time_start = time(NULL);
    m_Mixer->doIt(5);
    time_end = time(NULL);
    x = time_start - time_end;
    time_start = time(NULL);
    m_Mixer->m_Timer->sleep_for_milliseconds(5*1000);
    time_end = time(NULL);
    y = time_start - time_end;
          // testing
    EXPECT_EQ(x, y);
    T t; t.stop();
}
*/

