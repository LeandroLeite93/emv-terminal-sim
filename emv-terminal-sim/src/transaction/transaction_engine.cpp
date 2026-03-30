#include "transaction/transaction_engine.hpp"

#include "log/logger.hpp"
#include "output/formatter.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

TransactionEngine::TransactionEngine(IReader& reader)
    : reader_(reader) {}

void TransactionEngine::run() {
    Logger::info("Starting transaction");

    setState(TransactionState::Idle);

    context_.amount = askAmount();

    setState(TransactionState::WaitingForCard);
    if (!reader_.waitForCard()) {
        Logger::error("Failed while waiting for card");
        setState(TransactionState::Failed);
        return;
    }

    setState(TransactionState::CardDetected);
    Logger::info("Card detected");

    context_.card = reader_.readCard();
    Logger::info("Reading card data");

    setState(TransactionState::ApplicationSelection);
    const int appIndex = askApplicationSelection(*context_.card);
    const auto& selectedApp = context_.card->applications.at(static_cast<std::size_t>(appIndex));

    context_.selectedApplicationLabel = selectedApp.label;
    context_.selectedAid = selectedApp.aid;

    Logger::debug("Selected application: " + context_.selectedApplicationLabel +
                  " (" + context_.selectedAid + ")");

    setState(TransactionState::RiskAnalysis);
    Logger::info("Applying risk rules");

    context_.riskResult = riskEngine_.evaluate(*context_.card, context_.amount);

    setState(TransactionState::Completed);

    std::cout << Formatter::formatTransactionResult(
        *context_.card,
        context_.selectedApplicationLabel,
        context_.amount,
        *context_.riskResult
    );
}

double TransactionEngine::askAmount() const {
    double amount = 0.0;

    while (true) {
        std::cout << "Enter amount: ";
        std::cin >> amount;

        if (std::cin.fail() || amount <= 0.0) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid amount. Try again.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return amount;
    }
}

int TransactionEngine::askApplicationSelection(const CardProfile& card) const {
    std::cout << "\nAvailable applications:\n";
    for (std::size_t i = 0; i < card.applications.size(); ++i) {
        std::cout << "  " << (i + 1)
                  << ". " << card.applications[i].label
                  << " [" << card.applications[i].aid << "]\n";
    }

    int option = 0;
    while (true) {
        std::cout << "Select application: ";
        std::cin >> option;

        if (std::cin.fail() || option < 1 || option > static_cast<int>(card.applications.size())) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid option. Try again.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return option - 1;
    }
}

void TransactionEngine::setState(TransactionState newState) {
    context_.state = newState;
    Logger::debug(std::string("Transaction state changed to: ") + stateToString(newState));
}

const char* TransactionEngine::stateToString(TransactionState state) const {
    switch (state) {
        case TransactionState::Idle:
            return "Idle";
        case TransactionState::WaitingForCard:
            return "WaitingForCard";
        case TransactionState::CardDetected:
            return "CardDetected";
        case TransactionState::ApplicationSelection:
            return "ApplicationSelection";
        case TransactionState::RiskAnalysis:
            return "RiskAnalysis";
        case TransactionState::Completed:
            return "Completed";
        case TransactionState::Failed:
            return "Failed";
        default:
            return "Unknown";
    }
}