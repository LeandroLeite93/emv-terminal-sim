#pragma once

#include <string>
#include <vector>

struct ApplicationProfile {
    std::string aid;
    std::string label;
    int priority {};
};

struct CardProfile {
    std::string pan;
    std::string maskedPan;
    std::string expiry;     // YYMM
    std::string holderName;
    std::string brand;

    bool expired {false};
    bool blocked {false};

    std::vector<ApplicationProfile> applications;
};