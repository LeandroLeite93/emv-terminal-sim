#include "risk/risk_engine.hpp"

RiskResult RiskEngine::evaluate(const CardProfile& card, double amount) const {
    if (card.blocked) {
        return {TransactionDecision::Declined, "Card blocked", "05"};
    }

    if (card.expired) {
        return {TransactionDecision::Declined, "Card expired", "54"};
    }

    if (amount <= 0.0) {
        return {TransactionDecision::Error, "Invalid amount", "96"};
    }

    if (amount > 200.00) {
        return {TransactionDecision::GoOnline, "Amount above offline threshold", "10"};
    }

    return {TransactionDecision::Approved, "Approved offline", "00"};
}