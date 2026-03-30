#pragma once

#include "card/card_profile.hpp"

#include <string>

enum class TransactionDecision {
    Approved,
    Declined,
    GoOnline,
    Error
};

struct RiskResult {
    TransactionDecision decision {TransactionDecision::Error};
    std::string reason;
    std::string authCode;
};

class RiskEngine {
public:
    RiskResult evaluate(const CardProfile& card, double amount) const;
};