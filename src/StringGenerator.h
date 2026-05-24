#pragma once
#include <string>
#include <vector>
#include <random>
#include <algorithm>

// Генерирует массивы строк для тестирования алгоритмов сортировки.
// Алфавит: A-Z (26) + a-z (26) + 0-9 (10) + !@#%:;^&*()- (12) = 74 символа
class StringGenerator {
public:
    static constexpr const char* ALPHABET =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"
        "0123456789!@#%:;^&*()-";
    static constexpr int ALPHA_SIZE = 74;
    static constexpr int MIN_LEN    = 10;
    static constexpr int MAX_LEN    = 200;
    static constexpr int PREFIX_LEN = 10;

    explicit StringGenerator(unsigned seed = 42)
        : rng_(seed), lenDist_(MIN_LEN, MAX_LEN), charDist_(0, ALPHA_SIZE - 1)
    {}

    std::vector<std::string> generateRandom(int n) {
        std::vector<std::string> arr(n);
        for (auto& s : arr) s = randomString();
        return arr;
    }

    std::vector<std::string> generateReverseSorted(int n) {
        auto arr = generateRandom(n);
        std::sort(arr.begin(), arr.end());
        std::reverse(arr.begin(), arr.end());
        return arr;
    }

    std::vector<std::string> generateAlmostSorted(int n) {
        auto arr = generateRandom(n);
        std::sort(arr.begin(), arr.end());
        int swaps = std::max(1, n / 10);
        std::uniform_int_distribution<int> idxDist(0, n - 1);
        for (int i = 0; i < swaps; i++) {
            int a = idxDist(rng_);
            int b = idxDist(rng_);
            std::swap(arr[a], arr[b]);
        }
        return arr;
    }

    std::vector<std::string> generateCommonPrefix(int n) {
        std::string prefix;
        prefix.reserve(PREFIX_LEN);
        for (int i = 0; i < PREFIX_LEN; i++)
            prefix += ALPHABET[charDist_(rng_)];

        std::vector<std::string> arr(n);
        for (auto& s : arr) {
            s = prefix + randomString(MIN_LEN, MAX_LEN - PREFIX_LEN);
        }
        return arr;
    }

private:
    std::mt19937 rng_;
    std::uniform_int_distribution<int> lenDist_;
    std::uniform_int_distribution<int> charDist_;

    std::string randomString(int minLen = MIN_LEN, int maxLen = MAX_LEN) {
        std::uniform_int_distribution<int> ld(minLen, maxLen);
        int len = ld(rng_);
        std::string s;
        s.reserve(len);
        for (int i = 0; i < len; i++)
            s += ALPHABET[charDist_(rng_)];
        return s;
    }
};
