#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <Tuple.hpp>

struct SomeObj {
    int Call(int x) const {
        return x + 1;
    }
};

TEST(InvokeTest, LamdaFunction) {
    auto lambda1 = [](int x, std::string&& str) -> int {
        return x + str.size();
    };
    auto lambda2 = [](int x, std::string& str) -> int {
        return x - str.size();
    };
    std::string s = "C++";
    ASSERT_EQ(Invoke(lambda2, 10, s), 7);
    ASSERT_EQ(Invoke(lambda1, 10, std::move(s)), 13);
}

TEST(InvokeTest, ClassMethod) {
    SomeObj obj;
    ASSERT_EQ(Invoke(&SomeObj::Call, obj, 10), 11);
}

TEST(ApplyTest, ApplyTest) {
    Tuple<SomeObj, int> t(SomeObj{}, 10);
    ASSERT_EQ(Apply(&SomeObj::Call, t), 11);
}


