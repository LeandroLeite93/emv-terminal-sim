#include "reader/mock_reader.hpp"

#include "log/logger.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

MockReader::MockReader() {
    loadMockCards();
}

bool MockReader::connect() {
    connected_ = true;
    Logger::info("Mock reader connected");
    return true;
}

void MockReader::disconnect() {
    connected_ = false;
    Logger::info("Mock reader disconnected");
}

bool MockReader::waitForCard() {
    if (!connected_) {
        Logger::error("Reader not connected");
        return false;
    }

    Logger::info("Waiting for virtual card...");
    return true;
}

CardProfile MockReader::readCard() {
    if (!connected_) {
        throw std::runtime_error("Cannot read card: reader not connected");
    }

    const int index = askCardSelection();
    Logger::info("Virtual card selected");
    return cards_.at(static_cast<std::size_t>(index));
}

void MockReader::loadMockCards() {
    cards_.push_back(CardProfile{
        "5555444433331111",
        "5555********1111",
        "2812",
        "JOAO SILVA",
        "Mastercard",
        false,
        false,
        {
            {"A0000000041010", "Mastercard Credit", 1},
            {"A0000000043060", "Mastercard Debit", 2}
        }
    });

    cards_.push_back(CardProfile{
        "4111111111111111",
        "4111********1111",
        "2508",
        "MARIA SOUZA",
        "Visa",
        true,
        false,
        {
            {"A0000000031010", "Visa Credit", 1}
        }
    });

    cards_.push_back(CardProfile{
        "5066990012345678",
        "5066********5678",
        "2911",
        "CLIENTE TESTE",
        "Elo",
        false,
        true,
        {
            {"A0000001053010", "Elo Credit", 1}
        }
    });
}

int MockReader::askCardSelection() const {
    std::cout << "\nAvailable mock cards:\n";
    for (std::size_t i = 0; i < cards_.size(); ++i) {
        std::cout << "  " << (i + 1)
                  << ". " << cards_[i].brand
                  << " - " << cards_[i].maskedPan
                  << " - " << cards_[i].holderName
                  << '\n';
    }

    int option = 0;
    while (true) {
        std::cout << "Select a card: ";
        std::cin >> option;

        if (std::cin.fail() || option < 1 || option > static_cast<int>(cards_.size())) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid option. Try again.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return option - 1;
    }
}