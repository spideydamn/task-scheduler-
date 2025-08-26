#include <gtest/gtest.h>
#include <lib/scheduler.h>
#include <cmath>

TEST(SchedulerSuite, ZeroArgsTest) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](){return 128;});

    ASSERT_EQ(scheduler.getResult<int>(id1), 128);
}

TEST(SchedulerSuite, OneArgTest) {
    int a = 128;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](int a){return a * 2;}, a);

    ASSERT_EQ(scheduler.getResult<int>(id1), 256);
}

TEST(SchedulerSuite, TwoArgsTest) {
    int a = 128;
    int b = 4;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](int a, int b){return a * b;}, a, b);

    ASSERT_EQ(scheduler.getResult<int>(id1), 512);
}

TEST(SchedulerSuite, RootsTest) {
    float a = 1;
    float b = -2;
    float c = 0;

    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](float a, float c){return -4 * a * c;}, a, c);
    auto id2 = scheduler.add([](float b, float v){return b * b + v;}, b, scheduler.getFutureResult<float>(id1));
    auto id3 = scheduler.add([](float b, float d){return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id4 = scheduler.add([](float b, float d){return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));
    auto id5 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id3));
    auto id6 = scheduler.add([](float a, float v){return v/(2*a);}, a, scheduler.getFutureResult<float>(id4));

    scheduler.executeAll();

    ASSERT_EQ(scheduler.getResult<float>(id5), 0);
    ASSERT_EQ(scheduler.getResult<float>(id6), 2);
}