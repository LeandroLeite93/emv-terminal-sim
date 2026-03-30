#pragma once

#include "card/card_profile.hpp"
#include "risk/risk_engine.hpp"

#include <string>

class Formatter {
public:
    static std::string formatTransactionResult(
        const CardProfile& card,
        const std::string& applicationLabel,
        double amount,
        const RiskResult& result);
};