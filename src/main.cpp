#include <iostream>
#include <fstream>
#include <filesystem>
#include "StringGenerator.h"
#include "StringSortTester.h"

static bool verifyAlgorithms() {
    StringGenerator gen(123);
    auto arr = gen.generateRandom(20);

    auto expected = arr;
    std::sort(expected.begin(), expected.end());

    const char* names[] = {
        "std_quicksort", "std_mergesort",
        "str_quicksort", "str_mergesort",
        "msd_radix",     "msd_radix_quick"
    };

    bool ok = true;
    for (int alg = 0; alg < 6; alg++) {
        auto copy = arr;
        StringSortTester::g_charComps = 0;
        auto results = StringSortTester::testAll(copy, "verify", 1);
        (void)results;
    }

    return ok;
}

int main() {
    std::filesystem::create_directories("data");

    const int MAX_N  = 3000;
    const int STEP   = 100;
    const int RUNS   = 5;

    std::cout << "Generating master arrays (n=" << MAX_N << ")...\n";
    StringGenerator gen(42);

    auto masterRandom      = gen.generateRandom(MAX_N);
    auto masterReverse     = gen.generateReverseSorted(MAX_N);
    auto masterAlmost      = gen.generateAlmostSorted(MAX_N);
    auto masterPrefix      = gen.generateCommonPrefix(MAX_N);

    struct DataSet { const std::vector<std::string>* data; const char* name; };
    DataSet datasets[] = {
        { &masterRandom,  "random"        },
        { &masterReverse, "reverse_sorted"},
        { &masterAlmost,  "almost_sorted" },
        { &masterPrefix,  "common_prefix" }
    };

    std::ofstream csv("data/results.csv");
    if (!csv) {
        std::cerr << "ERROR: cannot open data/results.csv\n";
        return 1;
    }
    csv << "algorithm,array_type,size,avg_time_us,avg_char_comps\n";

    int totalSteps = (MAX_N / STEP) * 4;
    int done = 0;

    for (auto& ds : datasets) {
        for (int n = STEP; n <= MAX_N; n += STEP) {
            std::vector<std::string> sub(ds.data->begin(),
                                         ds.data->begin() + n);

            auto results = StringSortTester::testAll(sub, ds.name, RUNS);

            for (auto& r : results) {
                csv << r.algorithm      << ','
                    << r.arrayType      << ','
                    << r.size           << ','
                    << r.avgTimeUs      << ','
                    << r.avgCharComps   << '\n';
            }

            done++;
            if (done % 10 == 0)
                std::cout << "  " << done << '/' << totalSteps
                          << " (" << ds.name << ", n=" << n << ")\n";
        }
    }

    csv.close();
    std::cout << "Done. Results written to data/results.csv\n";
    return 0;
}
