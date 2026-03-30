#pragma once

#include "reader/ireader.hpp"
#include "risk/risk_engine.hpp"
#include "transaction/transaction_types.hpp"

class TransactionEngine {
public:
    explicit TransactionEngine(IReader& reader);

    void run();

private:
    IReader& reader_;
    RiskEngine riskEngine_;
    TransactionContext context_;

    double askAmount() const;
    int askApplicationSelection(const CardProfile& card) const;

    void setState(TransactionState newState);
    const char* stateToString(TransactionState state) const;
};