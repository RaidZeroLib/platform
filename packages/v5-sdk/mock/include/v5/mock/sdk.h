// What <v5/sdk.h> does in a test on the host
#pragma once

#include <v5/mock/functions.h>

#include <array>
#include <chrono>

namespace v5::mock {

// Every function of <v5/sdk.h> goes to the Sdk that is alive, which has a member with the same name for each. The ones
// about ports and time answer from plug() and advance(), and can be replaced like any other. Not thread-safe.
class Sdk : public Functions {
  public:
    // Aborts if another is alive
    Sdk();
    ~Sdk();
    Sdk(const Sdk&) = delete;
    Sdk& operator=(const Sdk&) = delete;
    Sdk(Sdk&&) = delete;
    Sdk& operator=(Sdk&&) = delete;

    // Ports are 1 to 21, as on the brain. They only change which type of device VEXos reports: functions of a device
    // that isn't plugged in still do what the test says.
    void plug(int port, V5_DeviceType type);
    void unplug(int port);
    V5_DeviceT device(int port);

    // Time starts at 0 and only moves here
    void advance(std::chrono::microseconds time);

  private:
    static constexpr int kDevices = 23;

    std::array<V5_Device, kDevices> devices_{};
    std::array<V5_DeviceType, kDevices> types_{};
    std::chrono::microseconds now_{};
};

}  // namespace v5::mock
