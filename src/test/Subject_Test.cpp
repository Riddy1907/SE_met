//
// Created by MK on 11.12.20.
//


#include "gtest/gtest.h"


#define protected public
#define private public
#include "Subject.h"
#undef protected
#undef private
#include <Observer.h>
#include <Entleerer.h>
#include <Waage.h>


class SubjectTest: public ::testing::Test
{
protected:
    Entleerer* m_Entleerer1;
    Entleerer* m_Entleerer2;
    Subject* m_Subject ;
    Waage* m_Waage1;
    Waage* m_Waage2;

    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;
    std::string input;
    class To_Test : public Observer
    {
    public:
        bool m_bool = false;
        void update() override
        {
            m_bool = true;
        }
    };

    To_Test* toTest;


    virtual void SetUp()
    {
        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());

        //Waage::Waage()
        m_Waage1 = new Waage();
        m_Waage2 = new Waage();


        //Entleerer::Entleerer(float GrammProZeiteinheit, int dosierzeitInMS, Waage * myWaage)


        m_Entleerer1 = new Entleerer(200, 1, m_Waage1);
        m_Entleerer2 = new Entleerer(200, 1, m_Waage2);
        m_Subject = new Subject();
        toTest = new To_Test;

        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf());
    }

    virtual void TearDown()
    {
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
        delete m_Waage1;
        delete m_Waage2;
        delete m_Entleerer1;
        delete m_Entleerer2;
        delete m_Subject;
        delete toTest;

    }
};

TEST_F(SubjectTest, AddSubject)
{
    std::vector<Observer *> Observers = m_Subject->m_observers;
    int size_before = Observers.size();

    m_Subject->attach(m_Entleerer1);
    Observers = m_Subject->m_observers;
    int size_after = Observers.size();

    EXPECT_NE(size_before, size_after);
    size_before += 1;
    EXPECT_EQ(size_before, size_after);
}

TEST_F(SubjectTest, DetachSubject)
{
    m_Subject->attach(m_Entleerer1);
    m_Subject->attach(m_Entleerer2);
    auto Observers = m_Subject->m_observers;
    int size_before = Observers.size();

    m_Subject->detach(m_Entleerer2);
    Observers = m_Subject->m_observers;
    int size_after = Observers.size();

    EXPECT_NE(size_before, size_after);
    size_before -= 1;
    EXPECT_EQ(size_before, size_after);
}

TEST_F(SubjectTest, DetachNonAttachedSubject)
{
    m_Subject->attach(m_Entleerer1);
    //m_Subject->attach(m_Entleerer2);
    auto Observers = m_Subject->m_observers;
    int size_before = Observers.size();

    m_Subject->detach(m_Entleerer2);
    Observers = m_Subject->m_observers;
    int size_after = Observers.size();

    EXPECT_EQ(size_before, size_after);
    //EXPECT_NE(size_before, size_after);
    //size_before -= 1;

}

TEST_F(SubjectTest, UpdateSubjects)
{
    m_Subject->attach(toTest);
    m_Subject->attach(m_Entleerer2);
    m_Subject->attach(m_Entleerer1);
    bool m_bool = toTest->m_bool;
    EXPECT_FALSE(m_bool);
    m_Subject->notify();

    m_bool = toTest->m_bool;


    EXPECT_TRUE(m_bool);

}