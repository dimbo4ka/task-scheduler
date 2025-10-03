#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "TypeTraits.hpp"

TEST(TypeTraitsTests, IsSameV) {
    ASSERT_TRUE((IsSameV<const int, const int>));
    ASSERT_FALSE((IsSameV<const int, const int&>));
    ASSERT_TRUE((IsSameV<int, int>));
    ASSERT_FALSE((IsSameV<const int, int>));
}

TEST(TypeTraitsTests, IsVoidV) {
    ASSERT_TRUE((IsVoidV<void>));
    ASSERT_FALSE((IsVoidV<int>));
}

TEST(TypeTraitsTests, RemoveCVReference) {
    ASSERT_TRUE((IsSameV<RemoveCVRefT<int>, int>));
    ASSERT_TRUE((IsSameV<RemoveCVRefT<const int>, int>));
    ASSERT_TRUE((IsSameV<RemoveCVRefT<const int&>, int>));
    ASSERT_TRUE((IsSameV<RemoveCVRefT<int&>, int>));
    ASSERT_TRUE((IsSameV<RemoveCVRefT<int&&>, int>));
    ASSERT_TRUE((IsSameV<RemoveCVRefT<const int&&>, int>));
}
