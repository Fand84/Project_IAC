#include "Energy.h"

Energy::Energy(double initial, double max, double regenRate) noexcept
    : pool_(initial, max), regenRate_(regenRate)
{
}

void Energy::update(double deltaTime) noexcept
{
    if (deltaTime > 0.0 && regenRate_ > 0.0) {
        pool_.increase(regenRate_ * deltaTime);
    }
}

bool Energy::canAfford(int cost) const noexcept
{
    return cost >= 0 && pool_.getCurrent() >= static_cast<double>(cost);
}

bool Energy::consume(int cost) noexcept
{
    if (cost < 0) {
        return false;
    }
    return pool_.tryConsume(static_cast<double>(cost));
}

void Energy::reset(double initial) noexcept
{
    pool_.resetTo(initial);
}

double Energy::getCurrent() const noexcept
{
    return pool_.getCurrent();
}

double Energy::getMax() const noexcept
{
    return pool_.getMax();
}

double Energy::getRegenRate() const noexcept
{
    return regenRate_;
}

void Energy::setRegenRate(double rate) noexcept
{
    regenRate_ = rate;
}