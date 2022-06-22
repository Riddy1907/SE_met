//
// Created by Marwan Alkateb on 22.01.21.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"
#define protected public
#define private public
#include "InternalDevice.h"
#undef protected
#undef private


class TestingChild : InternalDevice
{
public:
    TestingChild() : InternalDevice(){}

    void doIt(float value) override {
        std::cout<< "Hi, i'm doing some testing using value " + std::to_string(value);
    }

    std::string getName() override{
        return "child";
    }
};

class InternalDeviceTest : public ::testing::Test {
protected:
    TestingChild* t_child;

    virtual void SetUp() {
        t_child = new TestingChild();
    }

    virtual void TearDown() {
        delete t_child;
    }
};


TEST_F(InternalDeviceTest, getName) {
    EXPECT_EQ("child", t_child->getName());
}


TEST_F(InternalDeviceTest, DefaultAssignmentofDeviceVerwalter) {
    EXPECT_NO_THROW(t_child->doIt(1.0));
}
