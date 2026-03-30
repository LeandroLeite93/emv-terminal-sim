#include "log/logger.hpp"
#include "reader/mock_reader.hpp"
#include "transaction/transaction_engine.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        Logger::info("Initializing EMV Terminal Simulator");

        MockReader reader;
        if (!reader.connect()) {
            Logger::error("Failed to connect reader");
            return 1;
        }

        TransactionEngine engine(reader);
        engine.run();

        reader.disconnect();
        Logger::info("Terminal shutdown");
        return 0;
    } catch (const std::exception& ex) {
        Logger::error(std::string("Unhandled exception: ") + ex.what());
        return 1;
    } catch (...) {
        Logger::error("Unknown unhandled exception");
        return 1;
    }
}