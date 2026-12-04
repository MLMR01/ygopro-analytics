// White-box lifecycle and seeded scenario tests in a dedicated worker.
#define main phase_one_fixture_main
#include "fixture.cpp"
#undef main

int main(int argc, char** argv) {
    try {
        require(argc == 4, "usage: worker CATALOG SCRIPTS cycles|seeds");
        std::ostringstream report;
        auto inputs = loadInputs(argv[1], argv[2], report, decks);
        if (std::string(argv[3]) == "cycles") {
            for (int i = 0; i < 10000; ++i) {
                Duel duel(inputs, seeds);
                require(duel.handle && !inputs.diagnostic[0], "initialization failed");
            }
            std::cout << "10000 cycles passed\n";
        } else {
            for (unsigned seed = 0; seed < 1000; ++seed) {
                seeds[0] = seed;
                std::mt19937 rng(seed);
                decks[0] = {gargoyle, axe, ookazi, sparks, darkMagician};
                std::shuffle(decks[0].begin(), decks[0].begin()+4, rng);
                std::ostringstream trace, history;
                run(inputs, trace, history, nullptr);
                std::cout << "seed " << seed << " order";
                for (auto code : decks[0]) std::cout << ' ' << code;
                std::cout << '\n';
            }
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
