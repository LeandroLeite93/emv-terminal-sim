#pragma once

#include "card/card_profile.hpp"

class IReader {
public:
    virtual ~IReader() = default;

    virtual bool connect() = 0;
    virtual void disconnect() = 0;
    virtual bool waitForCard() = 0;
    virtual CardProfile readCard() = 0;
};