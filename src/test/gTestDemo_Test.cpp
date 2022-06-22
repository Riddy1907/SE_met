#include <climits>
#include <string>
#include "gtest/gtest.h"

// make all private or protected elements public!
#define protected public
#define private public
// Add here the header where you want to access private methods or attributes
#include "VorhandeneZutaten.h"
#undef protected
#undef private

// Place normal includes here:
#include <sstream>
#include <stdexcept>

class gTestDemoTest: public ::testing::Test {
 protected:
  // for redirecting cout
  std::basic_streambuf<char> *orig_cout;
  std::stringstream redirected_cout;

  // for redirecting cin
  std::basic_streambuf<char> *orig_cin;
  std::stringstream redirected_cin;
  std::string input;

  // Define any elements you need in your tests
  std::string *my_string;

  virtual void SetUp() {
    my_string = new std::string;
    // Safe the original streams in case you want to redirect I/O
    orig_cin = std::cin.rdbuf();
    orig_cout = std::cout.rdbuf();
  }

  virtual void TearDown() {
    // Code here will be called immediately after each test
    // (right before the destructor).
    std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
    std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
    delete my_string;
  }
};

TEST_F(gTestDemoTest, AccessPrivateMethod) {
  // make sure you included the header of the class you want to test FIRST!!!
  // If the file is first included by another class or header you will get compiler errors!
  // Include the Header in the top of the test class and surround it like this:
  // #define protected public
  // #define private public
  // Add here the header where you want to access private methods or attributes
  // #include "WHATEVERYOUNEED.h"
  // #undef protected
  // #undef private

  // for the Example we use "VorhandeneZutaten.h" (see above)
  VorhandeneZutaten *zv;
  zv = new VorhandeneZutaten();

  // access the private attribute (or method) - zv->m_zutaten is private!
  EXPECT_EQ(zv->m_zutaten->size(), zv->getAnzahlVorhandeneZutaten());

  delete zv;
}


TEST_F(gTestDemoTest, RecirectCin) {
  // clean stream to get rid of any old stuff before redirecting
  redirected_cin.clear();

  // redirect cin to stream for testing
  orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
  // do not forget to set the stream back when you are done!!!!!!!!!!!!!!!
  // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!

  // Feed the Stream with the text you want to read via cin
  redirected_cin << "Dies ist ein Test" << std::endl << "über 2 Zeilen!" << std::endl;

  // read the text via cin
  std::cin >> input;    // reads only one word !!!
  EXPECT_EQ(input, "Dies"); // C++-strings are compared with EXPECT_EQ

  // use getline if you want to read a whole line (not stopping at whitespaces)
  char read_buf[256];
  std::cin.getline(read_buf, 256); // reads until end of line (or max size of buffer)
  EXPECT_STREQ(read_buf, " ist ein Test"); // Old-style C-Strings are compared with EXPECT_STREQ

  std::cin.getline(read_buf, 256); // reads until end of line (or max size of buffer)
  EXPECT_STREQ(read_buf, "über 2 Zeilen!"); // Old-style C-Strings are compared with EXPECT_STREQ
}


TEST_F(gTestDemoTest, RecirectCout) {
  // clean stream to get rid of any old stuff
  redirected_cout.clear();

  // redirect cout to your stream for testing (and store link to old cout)
  orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());
  // do not forget to set the stream back when you are done!!!!!!!!!!!!!!!
  // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!

  std::cout << "Dies ist ein Test" << std::endl;

  // we want use the stream as a string
  std::string s = redirected_cout.str();

  // Compare whatever you want to compare
  // find returns std::string::npos when string is not found
  EXPECT_NE(s.find("Dies ist ein Test"),std::string::npos);

  // redirect cout back to standard cout !!!!!!!!!!!!!!!!!!!!!!!!
  std::cout.rdbuf(orig_cout);
}

//**********************************************************
//******* Only needed to demonstrate Exceptions ************
class myexception: public std::exception
{
 public:
  virtual const char* what() const throw()
  {
    return "My exception happened";
  }
};

void AnyFunctionThrowingAnException(){
  myexception my_exc;
  throw my_exc;
};

// ***********************************************************

TEST_F(gTestDemoTest,ExceptionTest)
{
  // Test asserts that an exception is thrown and that the type of the exception is the one expected
  //https://stackoverflow.com/questions/23270078/test-a-specific-exception-type-is-thrown-and-the-exception-has-the-right-propert
  EXPECT_THROW(
      {
        try
        {
          AnyFunctionThrowingAnException();
        }
        catch( myexception e)
        {
          std::string tmp = e.what(); // now you have the error in a modern string
          //std::cerr << "****" << tmp << "***" << std::endl;
          EXPECT_NE(tmp.find("My exception"),std::string::npos);
          throw;
        }
      }, myexception);
}