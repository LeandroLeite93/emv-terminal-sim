#include "output/formatter.hpp"

#include <iomanip>
#include <sstream>

namespace {
std::string decisionToString(TransactionDecision decision) {
    switch (decision) {
        case TransactionDecision::Approved: return "APPROVED";
        case TransactionDecision::Declined: return "DECLINED";
        case TransactionDecision::GoOnline: return "GO ONLINE";
        case TransactionDecision::Error:    return "ERROR";
        default:                            return "UNKNOWN";
    }
}
}

std::string Formatter::formatTransactionResult(
    const CardProfile& card,
    const std::string& applicationLabel,
    double amount,
    const RiskResult& result) {

    std::ostringstream oss;
    oss << "\n======== TRANSACTION RESULT ========\n"
        << "Brand       : " << card.brand << '\n'
        << "Card        : " << card.maskedPan << '\n'
        << "Holder      : " << card.holderName << '\n'
        << "Application : " << applicationLabel << '\n'
        << std::fixed << std::setprecision(2)
        << "Amount      : " << amount << '\n'
        << "Status      : " << decisionToString(result.decision) << '\n'
        << "Auth Code   : " << result.authCode << '\n'
        << "Reason      : " << result.reason << '\n'
        << "====================================\n";

    return oss.str();
}