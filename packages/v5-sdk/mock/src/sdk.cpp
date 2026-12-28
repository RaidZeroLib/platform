#include <v5/mock/sdk.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace v5::mock {

namespace {

Sdk* alive = nullptr;

std::size_t indexOf(int port) {
    if (port < 1 || port > 21) {
        std::fprintf(stderr, "v5-sdk mock: there is no port %d\n", port);
        std::abort();
    }
    return port - 1;
}

}  // namespace

void detail::fail(const char* name, const char* problem, V5_DeviceT device) {
    std::fprintf(stderr, "v5-sdk mock: %s %s", name, problem);
    for (int port = 1; alive && port <= 21; port++) {
        if (device == alive->device(port)) {
            std::fprintf(stderr, " for port %d", port);
        }
    }
    std::fprintf(stderr, "\n");
    std::abort();
}

Functions& detail::functions(const char* name) {
    if (!alive) {
        fail(name, "was called without a v5::mock::Sdk");
    }
    return *alive;
}

Sdk::Sdk() {
    if (alive) {
        std::fprintf(stderr, "v5-sdk mock: there is already a v5::mock::Sdk\n");
        std::abort();
    }
    alive = this;

    vexDevicesGetNumber.returns(kDevices);
    vexDevicesGet.returns(devices_.data());
    vexDeviceGetByIndex = [this](uint32_t index) {
        if (index >= kDevices) {
            detail::fail("vexDeviceGetByIndex", "was called with an index that no device has");
        }
        return &devices_[index];
    };
    vexDevicesGetNumberByType = [this](V5_DeviceType type) {
        return static_cast<uint32_t>(std::count(types_.begin(), types_.end(), type));
    };
    vexDeviceGetStatus = [this](V5_DeviceType* types) {
        if (!types) {
            return -1;
        }
        std::copy(types_.begin(), types_.end(), types);
        return kDevices;
    };

    vexSystemTimeGet = [this] {
        return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(now_).count());
    };
    vexSystemHighResTimeGet = [this] { return static_cast<uint64_t>(now_.count()); };
    vexSystemPowerupTimeGet = [this] { return static_cast<uint64_t>(now_.count()); };

    vexTasksRun.returns(0);
}

Sdk::~Sdk() {
    alive = nullptr;
}

void Sdk::plug(int port, V5_DeviceType type) {
    types_[indexOf(port)] = type;
}

void Sdk::unplug(int port) {
    plug(port, kDeviceTypeNoSensor);
}

V5_DeviceT Sdk::device(int port) {
    return &devices_[indexOf(port)];
}

void Sdk::advance(std::chrono::microseconds time) {
    now_ += time;
}

}  // namespace v5::mock
