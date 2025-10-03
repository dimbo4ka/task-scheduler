#include <type_traits>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "Tuple.hpp"

TEST(TupleTests, GetFirst) {
    Tuple<int, size_t, std::string> t(23, 239, "mama");
    ASSERT_EQ(t.Get<0>(), 23);
}

TEST(TupleTests, GetSecond) {
    Tuple<int, size_t, std::string> t(23, 239, "mama");
    ASSERT_EQ(t.Get<1>(), 239);
}

TEST(TupleTests, EditByReference) {
    Tuple<int, size_t, std::string> t(23, 239, "mama");
    std::string& s = t.Get<2>();
    s[0] = 'l';
    ASSERT_EQ(t.Get<2>(), "lama");
}

TEST(TupleTests, SingleElement) {
    Tuple<std::string> t("Sigma");
    ASSERT_EQ(t.Get<0>(), "Sigma");

    t.Get<0>() = "Boy";
    ASSERT_EQ(t.Get<0>(), "Boy");
}

TEST(TupleTest, NonConstTie) {
    int x = 10;
    float y = 1.5f;
    auto t = Tie(x, y);
    t.Get<0>() = 5;
    t.Get<1>() = 0.0f;

    ASSERT_EQ(x, 5);
    ASSERT_EQ(y, 0.0f);
    ASSERT_TRUE((std::is_same_v<Tuple<int&, float&>, decltype(t)>));
}

TEST(TupleTest, ConstTie) {
    const int x = 10;
    const float y = 1.5f;
    auto t = Tie(x, y);

    ASSERT_EQ(&x, &t.Get<0>());
    ASSERT_EQ(&y, &t.Get<1>());
    ASSERT_TRUE((std::is_same_v<Tuple<const int&, const float&>, decltype(t)>));
}
