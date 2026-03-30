#pragma once

#include "reader/ireader.hpp"

#include <vector>

class MockReader : public IReader {
public:
    MockReader();

    bool connect() override;
    void disconnect() override;
    bool waitForCard() override;
    CardProfile readCard() override;

private:
    std::vector<CardProfile> cards_;
    bool connected_ {false};

    void loadMockCards();
    int askCardSelection() const;
};