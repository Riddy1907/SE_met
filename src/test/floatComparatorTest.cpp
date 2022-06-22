//
// Created by MK on 10.12.20.
//

#include "gtest/gtest.h"


#define protected public
#define private public
#include "floatComparator.h"
#undef protected
#undef private

class floatComparatorTest: public ::testing::Test
{
protected:
    floatComparator* fc;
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

        fc = new floatComparator();

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
    }

    virtual void TearDown()
    {
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete fc;
    }
};

TEST_F(floatComparatorTest, floatComparatorunequalTest)
{
    float test_float = 1;
    float test_float2 = 2;
    bool return_bool = fc->floatCompare(test_float,test_float2);
    EXPECT_FALSE(return_bool);
}

TEST_F(floatComparatorTest, floatComparatorequalTest)
{
    float test_float = 1;
    float test_float2 = 1;
    bool return_bool = fc->floatCompare(test_float,test_float2);
    EXPECT_TRUE(return_bool);

}

TEST_F(floatComparatorTest, floatComparatorequalwithplusTest)
{
    float test_float = 1;
    float test_float2 = 2;

    bool return_bool = fc->floatCompare(test_float,test_float2);
    EXPECT_FALSE(return_bool);


    test_float++;
    return_bool = fc->floatCompare(test_float,test_float2);
    EXPECT_TRUE(return_bool);
}
