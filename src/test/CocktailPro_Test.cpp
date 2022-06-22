//
// Created by MK on 23.12.20.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"

#define protected public
#define private public

#include "CocktailPro.h"
#include "Timer.h"

#undef protected
#undef private

#define RED std::string("\u001b[31m")
#define RESETCOLOR std::string("\u001B[0m")

//used to capture the cerr
class CerrRedirect {

public:
    CerrRedirect() {
        old = std::cerr.rdbuf(buffer.rdbuf()); // redirect cout to buffer stream
    }

    std::string getString() {
        return buffer.str(); // get string
    }

    ~CerrRedirect() {
        std::cerr.rdbuf(old); // reverse redirect
    }

private:
    std::stringstream buffer;
    std::streambuf *old;
};

std::string lastN(std::string input, int n) {
    int inputSize = input.size();
    return (n > 0 && inputSize > n) ? input.substr(inputSize - n) : "";
}

class CocktailProTest : public ::testing::Test {
protected:

    Timer* m_Timer;
    CocktailPro *m_CocktailPro;
    int argc;
    char *argv[4];
    CocktailPro *CocktailDModus;
    CocktailPro *CocktailMModus;
    CocktailPro *CocktailTModus;
    CocktailPro *CocktailXYModus;
    // for redirecting cout
    std::basic_streambuf<char> *orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char> *orig_cin;
    std::stringstream redirected_cin;
    std::string input;


    virtual void SetUp() {

        m_Timer = new Timer();
        m_Timer->set_Turbo(1);

        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());

        argc = 2;
        argv[1] = "-D";
        CocktailDModus = new CocktailPro(argc, argv); //Testing the -D Mode
        argv[1] = "-M";
        CocktailMModus = new CocktailPro(argc, argv); //Testing the -M Mode
        argv[1] = "-T";
        CocktailTModus = new CocktailPro(argc, argv); //Testing the -T Mode
        argv[1] = "XY";
        CocktailXYModus = new CocktailPro(argc, argv); //Testing invalid entry Mode

        argc = 1;
        m_CocktailPro = new CocktailPro(argc, nullptr); // used for everything elese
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
        delete m_CocktailPro;
        delete CocktailDModus;
        delete CocktailMModus;
        delete CocktailXYModus;
        delete CocktailTModus;
        Timer::getInstance()->set_Turbo(1);
    }
};


TEST_F(CocktailProTest, checkforDmodus) {

    EXPECT_EQ((CocktailDModus->m_modus), 'D');
}

TEST_F(CocktailProTest, checkforMmodus) {
    EXPECT_EQ((CocktailMModus->m_modus), 'M');
}

TEST_F(CocktailProTest, checkforTmodus) {
    EXPECT_EQ((CocktailTModus->m_modus), 'T');
}

TEST_F(CocktailProTest, checkforNonCompliantmodus) {
    EXPECT_EQ((CocktailXYModus->m_modus), 'T');
}

TEST_F(CocktailProTest, argcNotEqualTwo) {
    EXPECT_EQ((m_CocktailPro->m_modus), 'I');
}

TEST_F(CocktailProTest, startMModus) {
    CerrRedirect cerr;
    CocktailMModus->start();
    EXPECT_EQ("Running Valgrind!?\n", cerr.getString());
}

TEST_F(CocktailProTest, startDModus) {
    //bin mir nicht so wirklich sicher was wir hier noch testen können
    CocktailDModus->start();
    EXPECT_EQ(1000, Timer::getInstance()->m_booster);
}

//TEST_F(CocktailProTest, GetIntegerTest) {
//    int input_value = 1;
//    int return_value = m_CocktailPro->getInteger(input_value);
//    EXPECT_EQ(input_value, return_value);
//}


TEST_F(CocktailProTest, GetIntegerCINTest) {
    int input = 4;
    int return_value;
    redirected_cin << input;
    return_value = m_CocktailPro->getInteger();

    EXPECT_EQ(input, return_value);
}


TEST_F(CocktailProTest, IsNumberTrue) {
    std::string input = "1";
    bool return_bool = m_CocktailPro->Check_String_To_be_integer_or_minus_sign(input);
    EXPECT_TRUE(return_bool);
}

TEST_F(CocktailProTest, IsNumberFalse) {
    std::string input = "Hi";
    bool return_bool = m_CocktailPro->Check_String_To_be_integer_or_minus_sign(input);
    EXPECT_FALSE(return_bool);
}

TEST_F(CocktailProTest, StartTModusBoostChangeCheck) {
    //bin mir nicht so wirklich sicher was wir hier noch testen können
    CocktailTModus->m_continueMixingBool = false;
    CocktailTModus->start();


    EXPECT_EQ(Timer::getInstance()->m_booster, 10);
}

TEST_F(CocktailProTest, StartXYModusBoostChangeCheck) {
    //bin mir nicht so wirklich sicher was wir hier noch testen können
    CocktailXYModus->m_continueMixingBool = false;
    CocktailXYModus->start();


    EXPECT_EQ(Timer::getInstance()->m_booster, 10);
}

TEST_F(CocktailProTest, StartIModusCheckBoosterChange) {
    m_CocktailPro->m_continueMixingBool = false;
    m_CocktailPro->start();
    EXPECT_EQ(Timer::getInstance()->m_booster, 1);
}

TEST_F(CocktailProTest, DemoElseCheck) {
    int CocktailNumber = 999;
    m_CocktailPro->demo(CocktailNumber);
    std::string expected = RED + "Falsche Cocktailnummer!" + RESETCOLOR + "\n";
    EXPECT_EQ(lastN(redirected_cout.str(), expected.size()), expected);
}

TEST_F(CocktailProTest, ContinueMixingElseCheck) {
    int CocktailNumber = 999;
    redirected_cin << CocktailNumber;
    m_CocktailPro->continueMixing(true);
    std::string expected = RED + "Falsche Cocktailnummer!" + RESETCOLOR + "\n";
    EXPECT_EQ(lastN(redirected_cout.str(), expected.size()), expected);
}

// Case too many fingers
TEST_F(CocktailProTest, input_Validation) {
    int res = m_CocktailPro->input_Validation("this is supposed to make no sense");
    //std::string expected = RED + "MEEEP! Too many fingers on keyboard error!" + RESETCOLOR + "\n";
    //EXPECT_EQ(lastN(redirected_cout.str(), expected.size()), expected);
    EXPECT_EQ(-1, res);
}



TEST_F(CocktailProTest, ChcekString_To_Be_Integer_or_minus_sign) {
    std::string s = "-12";
    bool return_value = m_CocktailPro->Check_String_To_be_integer_or_minus_sign(s);
    EXPECT_TRUE(return_value);
    s = "---";
    return_value = m_CocktailPro->Check_String_To_be_integer_or_minus_sign(s);
    EXPECT_FALSE(return_value);
}





