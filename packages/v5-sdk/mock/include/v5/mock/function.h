// One function of <v5/sdk.h>, which a test controls
#pragma once

#include <v5/sdk/device.h>

#include <functional>
#include <map>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace v5::mock {

namespace detail {

// Aborts, naming the function. device is the one it was called for, or null.
[[noreturn]] void fail(const char* name, const char* problem, V5_DeviceT device = nullptr);

// A pointer to a mutable object, which the function may give a result through. V5_DeviceT is a handle.
template <typename Parameter>
inline constexpr bool isOutput = std::is_pointer_v<Parameter> && !std::is_same_v<Parameter, V5_DeviceT> &&
                                 std::is_object_v<std::remove_pointer_t<Parameter>> &&
                                 !std::is_const_v<std::remove_pointer_t<Parameter>>;

template <typename... Parameters>
inline constexpr bool takesDevice = false;

template <typename... Rest>
inline constexpr bool takesDevice<V5_DeviceT, Rest...> = true;

template <typename Parameter>
Parameter recorded(Parameter parameter) {
    return parameter;
}

inline std::string recorded(const char* text) {
    return text ? text : "";
}

}  // namespace detail

template <typename Signature, typename Call>
class SdkFunction;

// Records each call, then does what the test says. Until it says anything, a function that gives no result does
// nothing, and one that does aborts. A function may give one through any pointer to non-const, so one with such a
// pointer aborts too, and has to be replaced: a value given back alone would leave the pointer unfilled.
template <typename Result, typename... Parameters, typename Call>
class SdkFunction<Result(Parameters...), Call> {
    using Behavior = std::function<Result(Parameters...)>;
    static constexpr bool kHasOutputs = (detail::isOutput<Parameters> || ...);
    static constexpr bool kCanSetReturn = !std::is_void_v<Result> && !kHasOutputs;
    // What returns takes. void can't be a parameter, even of a returns that isn't allowed
    using Value = std::conditional_t<std::is_void_v<Result>, std::monostate, Result>;
    static constexpr bool kTakesDevice = detail::takesDevice<Parameters...>;

  public:
    explicit SdkFunction(const char* name) : name_(name) {
    }
    SdkFunction(const SdkFunction&) = delete;
    SdkFunction& operator=(const SdkFunction&) = delete;

    // Replaces what the function does, for every device
    SdkFunction& operator=(Behavior behavior) {
        behavior_ = std::move(behavior);
        deviceBehaviors_.clear();
        return *this;
    }

    // Always gives the caller value, except for devices with their own
    void returns(Value value)
        requires kCanSetReturn
    {
        behavior_ = returning(std::move(value));
    }

    void returns(V5_DeviceT device, Value value)
        requires(kCanSetReturn && kTakesDevice)
    {
        deviceBehaviors_[device] = returning(std::move(value));
    }

    // Every call, oldest first
    const std::vector<Call>& calls() const {
        return calls_;
    }

    const Call& last() const {
        if (calls_.empty()) {
            detail::fail(name_, "hasn't been called");
        }
        return calls_.back();
    }

    Result operator()(Parameters... parameters) {
        calls_.push_back(Call{detail::recorded(parameters)...});
        V5_DeviceT device = nullptr;

        Behavior behavior = behavior_;
        if constexpr (kTakesDevice) {
            device = first(parameters...);
            if (auto found = deviceBehaviors_.find(device); found != deviceBehaviors_.end()) {
                behavior = found->second;
            }
        }
        if (behavior) {
            return behavior(parameters...);
        }
        if constexpr (!std::is_void_v<Result> || kHasOutputs) {
            detail::fail(name_, "was called, but the test doesn't say what it gives", device);
        }
    }

  private:
    static Behavior returning(Value value)
        requires kCanSetReturn
    {
        return [value](Parameters...) { return value; };
    }

    template <typename... Rest>
    static V5_DeviceT first(V5_DeviceT device, const Rest&...) {
        return device;
    }

    const char* name_;
    Behavior behavior_;
    std::map<V5_DeviceT, Behavior> deviceBehaviors_;
    std::vector<Call> calls_;
};

}  // namespace v5::mock
