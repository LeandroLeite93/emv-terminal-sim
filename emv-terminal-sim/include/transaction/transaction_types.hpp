#pragma once

#include "card/card_profile.hpp"
#include "risk/risk_engine.hpp"

#include <optional>
#include <string>

enum class TransactionState {
    Idle,
    WaitingForCard,
    CardDetected,
    ApplicationSelection,
    RiskAnalysis,
    Completed,
    Failed
};

struct TransactionContext {
    double amount {0.0};
    std::optional<CardProfile> card;
    std::string selectedApplicationLabel;
    std::string selectedAid;
    std::optional<RiskResult> riskResult;
    TransactionState state {TransactionState::Idle};
};