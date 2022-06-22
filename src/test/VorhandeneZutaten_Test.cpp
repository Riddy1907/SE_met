#include <limits.h>
#include <string>
#include "gtest/gtest.h"


#define protected public
#define private public
#include "VorhandeneZutaten.h"
#undef protected
#undef private


#include <sstream>

class VorhandeneZutatenTest: public ::testing::Test
{
protected:
    VorhandeneZutaten* zv;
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
        zv = new VorhandeneZutaten();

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
        delete zv;
    }
};

TEST_F(VorhandeneZutatenTest,getAnzahlVorhandeneZutaten)
{
    EXPECT_EQ(17,zv->getAnzahlVorhandeneZutaten());
}

TEST_F(VorhandeneZutatenTest,FileZutatenDotTxtIsAvailable)
{
    // Test redirects the standard cout to another stream (redirected_cout)
    // this stream can be read and compared
    // after the test the normal cout is activated again

    redirected_cout.clear();
    zv->ZutatenDateiEinlesen("zutaten.txt");
    EXPECT_EQ("Oeffne Zutatendatei", redirected_cout.str().substr(0, 19));
    std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
    //std::string s = redirected_cout.str();
    //std::cout << "!!!" << s.substr(0,31) << "!!!" << std::endl;
}

TEST_F(VorhandeneZutatenTest,FileZutatenDotTxtIsNotAvailable)
{
    // Test asserts that an exception is thrown and that the type of the exception is the one expected
    //https://stackoverflow.com/questions/23270078/test-a-specific-exception-type-is-thrown-and-the-exception-has-the-right-propert
    EXPECT_THROW(
    {
        try
        {
            zv->ZutatenDateiEinlesen("xxxx.txt");
        }
        catch( std::string& e)
        {
            std::cout << e << std::endl;
            EXPECT_EQ("File not found", e.substr(0,14));
            throw;
        }
    }, std::string );
}

TEST_F(VorhandeneZutatenTest,AddEmptyZutatStringToZutaten)
{
    int size_before = zv->m_zutaten->size();
    std::string empty;
    empty.clear();
    zv->safeAddZutat(empty);
    int size_after = zv->m_zutaten->size();
    EXPECT_EQ(size_before,size_after);
}

TEST_F(VorhandeneZutatenTest,AddZutatStringToZutaten)
{
    int size_before = zv->m_zutaten->size();
    std::string Zutaten = "Test_Zutat";
    zv->safeAddZutat(Zutaten);
    int size_after = zv->m_zutaten->size();

    EXPECT_NE(size_before,size_after);
    size_before++;
    EXPECT_EQ(size_before,size_after);
}

TEST_F(VorhandeneZutatenTest,DebugModeTest)
{
    delete this->zv->m_zutaten;
    this->zv->m_zutaten = new std::vector<std::string>;
    bool DebugMode = true;
    zv->lesen(DebugMode);

    int size = zv->m_zutaten->size();

    EXPECT_EQ(size,12);
}

TEST_F(VorhandeneZutatenTest, WindowsLinuxFileCompabilityTest)
{
    std::string test_String_Linux = "Test";
    std::string test_String_Windows = "Test\r";
    EXPECT_NE(test_String_Linux, test_String_Windows);

    std::string return_string_Linux;
    std::string return_string_Windows;
    return_string_Linux = zv->WindowsLinuxStringCompability(test_String_Linux);
    return_string_Windows = zv->WindowsLinuxStringCompability(test_String_Windows);
    EXPECT_EQ(return_string_Linux, return_string_Windows);
    EXPECT_EQ(test_String_Linux, test_String_Windows);

}