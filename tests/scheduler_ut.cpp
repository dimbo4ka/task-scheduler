#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "scheduler.h"

struct A {
    A(int y) : x(y) {}
    void EmptyInvoke() {}
    int Get() {
        return x;
    }
    int x;
};

int GetProduct(int x, int y) {
    return x * y;
}

TEST(SchedulerTests, ReferenceArguments) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    int a = 1;
    int b = 2;
    auto id0 = sch.add(summator, a, b);
    a = 2;
    ASSERT_EQ(sch.getResult<int>(id0), 4);
}

TEST(SchedulerTests, СonstArguments) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    const int a = 1;
    const int b = 2;
    auto id0 = sch.add(summator, a, b);
    ASSERT_EQ(sch.getResult<int>(id0), 3);
}

TEST(SchedulerTests, СonstReferenceArguments) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    const int& a = 1;
    const int& b = 2;
    auto id0 = sch.add(summator, a, b);
    ASSERT_EQ(sch.getResult<int>(id0), 3);
}

TEST(SchedulerTests, CopyArguments) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    int a = 1, b = 2;
    auto id0 = sch.add(summator, MakeCopy(a), b);
    a = 2;
    ASSERT_EQ(sch.getResult<int>(id0), 3);
}

TEST(SchedulerTests, MoveOnlyArguments) {
    TTaskScheduler sch;
    auto invoker = [](std::unique_ptr<int> ptr) { 
        return *ptr += 2; 
    };
    std::unique_ptr ptr = std::make_unique<int>(2);
    auto id0 = sch.add(invoker, std::move(ptr));
    ASSERT_EQ(sch.getResult<int>(id0), 4);
}

TEST(SchedulerTests, LiteralArguments) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    auto id0 = sch.add(summator, 12, 11);
    ASSERT_EQ(sch.getResult<int>(id0), 23);
}

TEST(SchedulerTests, DoubleGetResult) {
    TTaskScheduler sch;
    auto summator = [](int x, int y) {return x + y;};
    int a = 1, b = 2;
    auto id0 = sch.add(summator, a, b);
    ASSERT_EQ(sch.getResult<int>(id0), 3);
    auto id1 = sch.add(summator, a, sch.getFutureResult<int>(id0));
    a = 2;
    ASSERT_EQ(sch.getResult<int>(id0), 3);
}

TEST(SchedulerTests, ZeroArguments) {
    TTaskScheduler sch;
    auto invoker = []() {return 239;};
    sch.add(invoker);
    sch.executeAll();
}

TEST(SchedulerTests, MethodPointer) {
    TTaskScheduler sch;
    A obj{239};
    auto id0 = sch.add(&A::Get, obj);
    auto id1 = sch.add(&A::Get, &obj);
    ASSERT_EQ(sch.getResult<int>(id0), 239);
    ASSERT_EQ(sch.getResult<int>(id1), 239);
}

TEST(SchedulerTests, ReturnTypeIsVoid) {
    TTaskScheduler sch;
    int a;
    int b;
    auto id0 = sch.add([&]() { a = 2; b = 3; });
    auto id1 = sch.add([&](const auto&) { return a + b; }, sch.getFutureResult<void>(id0));
    sch.executeAll();
    ASSERT_EQ(sch.getResult<int>(id1), 5);
}

TEST(SchedulerTests, ReferenceTasks) {
    TTaskScheduler sch;
    int a = 1;
    int b = 2;
    int c;
    auto id0 = sch.add([&](){ return c = a + b; });
    auto id1 = sch.add([&](int){ return a * b * c; }, sch.getFutureResult<int>(id0));
    ASSERT_EQ(sch.getResult<int>(id1), 6);
    ASSERT_EQ(c, 3);
}

TEST(SchedulerTests, FunctionPointer) {
    TTaskScheduler sch;
    auto id = sch.add(&GetProduct, 9, 10);
    ASSERT_EQ(sch.getResult<int>(id), 90);    
}

TEST(SchedulerTests, ManyTasks1) {
    TTaskScheduler sch;
    auto diff_functor = [](double x1, double x2) {
        return x1 - x2;
    };
    auto square_functor = [](double x) {
        return x * x;
    };

    double x1 = 1.0, y1 = 1.0, z1 = 1.0;
    double x2 = 0.0, y2 = 0.0, z2 = 0.0;

    auto x_diff = sch.add(diff_functor, x1, x2);
    auto y_diff = sch.add(diff_functor, y1, y2);
    auto z_diff = sch.add(diff_functor, z1, z2);

    auto x_square = sch.add(square_functor, sch.getFutureResult<double>(x_diff));
    auto y_square = sch.add(square_functor, sch.getFutureResult<double>(y_diff));
    auto z_square = sch.add(square_functor, sch.getFutureResult<double>(z_diff));

    auto distance = sch.add(
        [](double x, double y, double z) { return sqrt(x + y + z); }, 
        sch.getFutureResult<double>(x_square), 
        sch.getFutureResult<double>(y_square), 
        sch.getFutureResult<double>(z_square));

    ASSERT_DOUBLE_EQ(std::sqrt(3.0), sch.getResult<double>(distance));
}

TEST(SchedulerTests, ManyTasks2) {
    TTaskScheduler sch;
    double a = 3.0;
    double b = 4.0;
    double c = 5.0;
    auto diff_functor = [](double x1, double x2) {
        return x1 - x2;
    };
    auto mult_functor = [](double x1, double x2) {
        return x1 * x2;
    };

    auto p = sch.add(
            [](double a, double b, double c) { return (a + b + c) / 2.0; }, 
            a, b, c);

    auto id1 = sch.add(diff_functor, sch.getFutureResult<double>(p), a);
    auto id2 = sch.add(diff_functor, sch.getFutureResult<double>(p), b);
    auto id3 = sch.add(diff_functor, sch.getFutureResult<double>(p), c);

    auto id4 = sch.add(
            mult_functor,
            sch.getFutureResult<double>(id1),
            sch.getFutureResult<double>(id2));
    auto id5 = sch.add(
            mult_functor,
            sch.getFutureResult<double>(id3),
            sch.getFutureResult<double>(p));
    auto id6 = sch.add(
            mult_functor,
            sch.getFutureResult<double>(id4),
            sch.getFutureResult<double>(id5));
    auto area = sch.add([](double x) { return std::sqrt(x); }, 
                        sch.getFutureResult<double>(id6));
    ASSERT_EQ(sch.getResult<double>(area), 6.0);
}

TEST(SchedulerTests, GetResultIsVoid) {
    TTaskScheduler sch;
    int a;
    auto id = sch.add([&]() { a = 239; });
    sch.getResult<void>(id);
    ASSERT_EQ(a, 239);
}

TEST(SchedulerTests, EmptyExecuteAll) {
    TTaskScheduler sch;
    EXPECT_NO_THROW(sch.executeAll());
}
