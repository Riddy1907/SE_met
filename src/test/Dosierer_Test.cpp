//
// Created by Marwan Alkateb on 11.12.20.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"

#define protected public
#define private public

#include "Dosierer.h"

#undef protected
#undef private

static const float T_gramPerSecond{10};

#include "floatComparator.h"


class DosiererTest : public ::testing::Test {
protected:
    Dosierer *dosierer;
    Waage *waage;

    // for redirecting cout
    std::basic_streambuf<char> *orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char> *orig_cin;
    std::stringstream redirected_cin;

    std::string lastN(std::string input, int n) {
        int inputSize = input.size();
        return (n > 0 && inputSize > n) ? input.substr(inputSize - n) : "";
    }

    virtual void SetUp() {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());
        waage = new Waage;
        dosierer = new Dosierer(T_gramPerSecond, 1000, "", waage);

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
    }

    virtual void TearDown() {
        // Code here will be called immediately after each test
        // (right before the destructor).
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete waage;
        delete dosierer;
    }
};

TEST_F(DosiererTest, AkzeptanzkriteriumGibFuellstandAus) {
    dosierer->doIt(T_gramPerSecond);
    std::string expected;
    expected = " ist noch mit: ";
    expected.append(std::to_string(int(dosierer->getMFuellstandVariableProzent() * 10)));
    expected.append(" g  gefüllt\n\n");
    std::string s = lastN(redirected_cout.str(), expected.size());
    EXPECT_EQ(expected, s);
}

//Info: Der Name Dosierer wurde in der Header mit define festgelegt
    TEST_F(DosiererTest, getName) {
    EXPECT_EQ(dosierer->getName(), DOSIERER_NAME);
}

//TEST_F(DosiererTest, FuellstandZuBegin) {
//    bool is_equal = floatComparator::floatCompare(dosierer->m_Fuellstand, );
//    EXPECT_TRUE(is_equal);
//}

TEST_F(DosiererTest, CheckGrammProSekunde) {
    int stueckProZeit = dosierer->getStueckProZeit();
    EXPECT_EQ(T_gramPerSecond, stueckProZeit);
}


TEST_F(DosiererTest, refill) {
    int existingAmount = dosierer->getMFuellstandVariableProzent();
    dosierer->refill();
    int amountAfterRefill = dosierer->getMFuellstandVariableProzent();
    EXPECT_TRUE(amountAfterRefill >= existingAmount);
}



TEST_F(DosiererTest, Fuellstand_Ausgabe_Niemals_Kleiner_Null) {
    dosierer->m_FuellstandVariable = -1;
    dosierer->Fuellstand_Ausgabe_Niemals_Kleiner_Null();
    EXPECT_TRUE(dosierer->m_FuellstandVariable != -1);
}