#include <gtest/gtest.h>
#include <v5/mock/sdk.h>

using namespace std::chrono_literals;

extern "C" uint32_t timeFromC();

namespace {

template <typename Function>
concept Returns = requires(Function function) { function.returns({}); };
using Functions = v5::mock::Functions;
static_assert(Returns<decltype(Functions::vexDeviceMotorPositionGet)>);
static_assert(!Returns<decltype(Functions::vexDeviceImuAttitudeGet)>, "a struct");
static_assert(Returns<decltype(Functions::vexFileSize)>, "a handle isn't a result");
static_assert(!Returns<decltype(Functions::vexDeviceMotorVoltageSet)>);
static_assert(!Returns<decltype(Functions::vexFileClose)>);
static_assert(!Returns<decltype(Functions::vexDeviceGpsOriginGet)>, "two results");
static_assert(!Returns<decltype(Functions::vexDeviceVisionObjectGet)>, "a number and a struct");
static_assert(!Returns<decltype(Functions::vexDeviceMotorPositionRawGet)>, "a position and its time");

TEST(Setter, RecordsItsCalls) {
    v5::mock::Sdk sdk;
    vexDeviceMotorVoltageSet(vexDeviceGetByIndex(2), 6000);
    vexDeviceMotorVoltageSet(vexDeviceGetByIndex(3), -6000);

    ASSERT_EQ(sdk.vexDeviceMotorVoltageSet.calls().size(), 2);
    EXPECT_EQ(sdk.vexDeviceMotorVoltageSet.calls()[0].device, sdk.device(3));
    EXPECT_EQ(sdk.vexDeviceMotorVoltageSet.calls()[0].voltage, 6000);
    EXPECT_EQ(sdk.vexDeviceMotorVoltageSet.last().device, sdk.device(4));
    EXPECT_EQ(sdk.vexDeviceMotorVoltageSet.last().voltage, -6000);
}

TEST(Setter, CanBeReplaced) {
    v5::mock::Sdk sdk;
    int voltage = 0;
    sdk.vexDeviceMotorVoltageSet = [&](V5_DeviceT, int32_t sent) { voltage = sent; };
    vexDeviceMotorVoltageSet(sdk.device(1), 6000);
    EXPECT_EQ(voltage, 6000);
    EXPECT_EQ(sdk.vexDeviceMotorVoltageSet.last().voltage, 6000);
}

TEST(Getter, ReturnsWhatTheTestSays) {
    v5::mock::Sdk sdk;
    sdk.vexDeviceMotorPositionGet.returns(1.0);
    sdk.vexDeviceMotorPositionGet.returns(sdk.device(3), 90.0);
    EXPECT_EQ(vexDeviceMotorPositionGet(sdk.device(3)), 90.0);
    EXPECT_EQ(vexDeviceMotorPositionGet(sdk.device(4)), 1.0);

    sdk.vexDeviceMotorPositionGet = [&](V5_DeviceT device) { return device == sdk.device(3) ? 5.0 : 6.0; };
    EXPECT_EQ(vexDeviceMotorPositionGet(sdk.device(3)), 5.0);
    EXPECT_EQ(vexDeviceMotorPositionGet(sdk.device(4)), 6.0);
}

TEST(Getter, CanReturnPointers) {
    v5::mock::Sdk sdk;
    int file;
    sdk.vexFileOpen.returns(&file);
    EXPECT_EQ(vexFileOpen("auton.txt", "r"), &file);
    sdk.vexFileOpen.returns(nullptr);
    EXPECT_EQ(vexFileOpen("auton.txt", "r"), nullptr);
}

TEST(Getter, FillsInStructs) {
    v5::mock::Sdk sdk;
    sdk.vexDeviceImuAttitudeGet = [&](V5_DeviceT device, V5_DeviceImuAttitude* result) {
        result->yaw = device == sdk.device(5) ? 60.0 : 30.0;
    };
    V5_DeviceImuAttitude attitude;
    vexDeviceImuAttitudeGet(sdk.device(1), &attitude);
    EXPECT_EQ(attitude.yaw, 30.0);
    vexDeviceImuAttitudeGet(sdk.device(5), &attitude);
    EXPECT_EQ(attitude.yaw, 60.0);
}

TEST(Text, IsCopied) {
    v5::mock::Sdk sdk;
    char text[] = "before";
    sdk.vexControllerTextSet.returns(true);
    EXPECT_TRUE(vexControllerTextSet(kControllerMaster, 1, 1, text));
    vexDisplayPrintf(0, 0, 1, "%s %d %.1f", text, 5, 2.5);
    text[0] = 'B';
    EXPECT_EQ(sdk.vexControllerTextSet.last().buf, "before");
    EXPECT_EQ(sdk.vexDisplayPrintf.last().text, "before 5 2.5");
}

TEST(Ports, ReportWhatIsPluggedIn) {
    v5::mock::Sdk sdk;
    sdk.plug(3, kDeviceTypeMotorSensor);
    sdk.plug(21, kDeviceTypeImuSensor);
    V5_DeviceType types[V5_MAX_DEVICE_PORTS];
    ASSERT_EQ(vexDeviceGetStatus(types), vexDevicesGetNumber());
    EXPECT_EQ(types[0], kDeviceTypeNoSensor);
    EXPECT_EQ(types[2], kDeviceTypeMotorSensor);
    EXPECT_EQ(types[20], kDeviceTypeImuSensor);
    EXPECT_EQ(vexDevicesGetNumberByType(kDeviceTypeMotorSensor), 1);
    EXPECT_EQ(vexDeviceGetByIndex(2), sdk.device(3));

    sdk.unplug(3);
    EXPECT_EQ(vexDevicesGetNumberByType(kDeviceTypeMotorSensor), 0);

    sdk.vexDeviceGetStatus = [](V5_DeviceType*) { return -1; };
    EXPECT_EQ(vexDeviceGetStatus(types), -1);
}

TEST(Time, OnlyMovesWithTheTest) {
    v5::mock::Sdk sdk;
    EXPECT_EQ(vexSystemTimeGet(), 0);
    sdk.advance(10ms);
    sdk.advance(500us);
    vexTasksRun();
    EXPECT_EQ(vexSystemTimeGet(), 10);
    EXPECT_EQ(timeFromC(), 10);
    EXPECT_EQ(vexSystemHighResTimeGet(), 10500);
}

TEST(Sdk, StartsOver) {
    {
        v5::mock::Sdk sdk;
        sdk.plug(1, kDeviceTypeMotorSensor);
        vexTasksRun();
    }
    v5::mock::Sdk sdk;
    EXPECT_EQ(vexDevicesGetNumberByType(kDeviceTypeMotorSensor), 0);
    EXPECT_TRUE(sdk.vexTasksRun.calls().empty());
}

TEST(MistakeDeathTest, Aborts) {
    EXPECT_DEATH(vexSystemTimeGet(), "vexSystemTimeGet was called without a v5::mock::Sdk");
    v5::mock::Sdk sdk;
    EXPECT_DEATH(v5::mock::Sdk(), "already a v5::mock::Sdk");
    EXPECT_DEATH(sdk.plug(22, kDeviceTypeMotorSensor), "no port 22");
    EXPECT_DEATH(vexDeviceGetByIndex(23), "vexDeviceGetByIndex");
    EXPECT_DEATH(sdk.vexTasksRun.last(), "vexTasksRun hasn't been called");

    sdk.vexDeviceMotorPositionGet.returns(sdk.device(3), 90.0);
    EXPECT_DEATH(vexDeviceMotorPositionGet(sdk.device(4)), "vexDeviceMotorPositionGet was called.* for port 4");
    V5_DeviceImuAttitude attitude;
    EXPECT_DEATH(vexDeviceImuAttitudeGet(sdk.device(1), &attitude), "vexDeviceImuAttitudeGet was called.* for port 1");
}

}  // namespace
