#pragma once
#include <algorithm>
#include <ostream>
#include <type_traits>

template <typename T>
class BoundedValue {
    static_assert(std::is_arithmetic_v<T>, "BoundedValue requires an arithmetic type (int, double, etc.)");

private:
    T current_{};
    T max_{};

public:
    constexpr BoundedValue() noexcept = default;

    constexpr BoundedValue(T initial, T maxValue) noexcept
        : current_(std::clamp(initial, T{ 0 }, maxValue)),
        max_(maxValue > T{ 0 } ? maxValue : T{ 0 }) {
    }

    [[nodiscard]] constexpr T getCurrent() const noexcept { return current_; }
    [[nodiscard]] constexpr T getMax() const noexcept { return max_; }

    [[nodiscard]] constexpr bool isEmpty() const noexcept { return current_ <= T{ 0 }; }
    [[nodiscard]] constexpr bool isFull() const noexcept { return current_ >= max_; }

    [[nodiscard]] constexpr double getRatio() const noexcept {
        if (max_ <= T{ 0 }) return 0.0;
        return static_cast<double>(current_) / static_cast<double>(max_);
    }

    constexpr void increase(T amount) noexcept {
        if (amount > T{ 0 }) {
            current_ = std::min(max_, current_ + amount);
        }
    }

    constexpr bool tryConsume(T amount) noexcept {
        if (amount < T{ 0 } || current_ < amount) {
            return false;
        }
        current_ -= amount;
        return true;
    }

    constexpr void resetTo(T value) noexcept {
        current_ = std::clamp(value, T{ 0 }, max_);
    }

    constexpr void resetToMax() noexcept {
        current_ = max_;
    }

    constexpr bool operator==(const BoundedValue& other) const noexcept = default;

    constexpr BoundedValue& operator+=(T amount) noexcept {
        increase(amount);
        return *this;
    }

    constexpr BoundedValue& operator-=(T amount) noexcept {
        if (amount > T{ 0 }) {
            current_ = std::max(T{ 0 }, current_ - amount);
        }
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const BoundedValue& val) {
        return os << val.current_ << '/' << val.max_;
    }
};