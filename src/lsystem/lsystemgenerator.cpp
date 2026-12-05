#include "lsystemgenerator.h"
#include "lsystemgenerator.h"
#include <iostream>

std::vector<std::string> LSystemGenerator::generate(const LSystemPreset &preset, int iterations,
                                                    std::size_t maxSymbols) {
    std::vector<std::string> current = preset.initiator;

    for (int i = 0; i < iterations; i++) {
        std::vector<std::string> next;
        next.reserve(current.size() * 2);

        for (const std::string &symbol : current) {
            auto rule = preset.rules.find(symbol);
            if (rule != preset.rules.end()) {
                next.insert(next.end(), rule->second.begin(), rule->second.end());   // replace
            } else {
                next.push_back(symbol);                                              // keep as is
            }
        }

        if (next.size() > maxSymbols) {
            std::cerr << "L-system \"" << preset.name << "\" stopped at iteration " << i
                      << ": the next iteration would have " << next.size() << " symbols." << std::endl;
            break;
        }
        current = std::move(next);
    }

    return current;
}