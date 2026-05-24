#pragma once
#include <string>
#include <vector>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <iostream>

// ─────────────────────────────────────────────────────────────────────────────
// StringSortTester
//
// Измеряет время выполнения (микросекунды) и число посимвольных сравнений для
// шести алгоритмов сортировки строк:
//   1. std_quicksort   — обычный QuickSort (схема Lomuto, средний элемент)
//   2. std_mergesort   — обычная сортировка слиянием
//   3. str_quicksort   — тернарный строковый QuickSort (Седжвик)
//   4. str_mergesort   — строковый MergeSort с учётом LCP
//   5. msd_radix       — MSD-поразрядная сортировка
//   6. msd_radix_quick — MSD-поразрядная сортировка с отсечением на str_quicksort
//
// Подсчёт посимвольных сравнений:
//   Стандартные алгоритмы  : каждое сравнение a[i] vs b[i] внутри компаратора.
//   Специализированные     : каждый вызов charAt() (каждое обращение к символу).
// ─────────────────────────────────────────────────────────────────────────────

class StringSortTester {
public:
    struct Result {
        std::string algorithm;
        std::string arrayType;
        int         size;
        double      avgTimeUs;
        long long   avgCharComps;
    };

    static bool isSorted(const std::vector<std::string>& a) {
        for (int i = 1; i < (int)a.size(); i++)
            if (a[i] < a[i-1]) return false;
        return true;
    }

    static std::vector<Result> testAll(const std::vector<std::string>& arr,
                                       const std::string& arrayType,
                                       int numRuns = 5)
    {
        static const char* names[] = {
            "std_quicksort", "std_mergesort",
            "str_quicksort", "str_mergesort",
            "msd_radix",     "msd_radix_quick"
        };

        std::vector<Result> results;
        int n = (int)arr.size();

        for (int alg = 0; alg < 6; alg++) {
            long long totalUs    = 0;
            long long totalComps = 0;

            for (int run = 0; run < numRuns; run++) {
                auto copy = arr;
                g_charComps = 0;

                auto t0 = std::chrono::high_resolution_clock::now();
                runAlgorithm(alg, copy);
                auto t1 = std::chrono::high_resolution_clock::now();

                if (run == 0 && !isSorted(copy)) {
                    std::cerr << "SORT ERROR: " << names[alg]
                              << " did not produce sorted output!\n";
                }

                totalUs    += std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
                totalComps += g_charComps;
            }

            results.push_back({
                names[alg],
                arrayType,
                n,
                (double)totalUs    / numRuns,
                (long long)(totalComps / numRuns)
            });
        }
        return results;
    }

    static long long g_charComps;

private:
    static void runAlgorithm(int id, std::vector<std::string>& a) {
        int n = (int)a.size();
        if (n <= 1) return;
        switch (id) {
            case 0: stdQuickSort(a, 0, n - 1);  break;
            case 1: { std::vector<std::string> tmp(n); stdMergeSort(a, 0, n - 1, tmp); } break;
            case 2: strQuickSort(a, 0, n - 1, 0); break;
            case 3: {
                auto nodes = strMergeSortRec(a, 0, n - 1);
                for (int i = 0; i < n; i++) a[i] = nodes[i].str;
            } break;
            case 4: { std::vector<std::string> aux(n); msdSort(a, aux, 0, n - 1, 0); }  break;
            case 5: { std::vector<std::string> aux(n); msdSortQ(a, aux, 0, n - 1, 0); } break;
        }
    }

    static bool strLess(const std::string& a, const std::string& b) {
        int n = (int)std::min(a.size(), b.size());
        for (int i = 0; i < n; i++) {
            g_charComps++;
            unsigned char ca = (unsigned char)a[i];
            unsigned char cb = (unsigned char)b[i];
            if (ca != cb) return ca < cb;
        }
        return a.size() < b.size();
    }

    static void stdQuickSort(std::vector<std::string>& a, int l, int r) {
        if (l >= r) return;
        std::swap(a[l], a[l + (r - l) / 2]);
        const std::string pivot = a[l];
        std::swap(a[l], a[r]);
        int store = l;
        for (int k = l; k < r; k++) {
            if (strLess(a[k], pivot)) {
                std::swap(a[store], a[k]);
                store++;
            }
        }
        std::swap(a[store], a[r]);
        stdQuickSort(a, l, store - 1);
        stdQuickSort(a, store + 1, r);
    }

    static void stdMergeSort(std::vector<std::string>& a, int l, int r,
                              std::vector<std::string>& tmp)
    {
        if (l >= r) return;
        int m = l + (r - l) / 2;
        stdMergeSort(a, l, m, tmp);
        stdMergeSort(a, m + 1, r, tmp);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) {
            if (strLess(a[j], a[i])) tmp[k++] = a[j++];
            else                      tmp[k++] = a[i++];
        }
        while (i <= m) tmp[k++] = a[i++];
        while (j <= r)  tmp[k++] = a[j++];
        for (int x = l; x <= r; x++) a[x] = tmp[x];
    }

    static int charAtI(const std::string& s, int d) {
        g_charComps++;
        if (d >= (int)s.size()) return -1;
        return (unsigned char)s[d];
    }

    static void strQuickSort(std::vector<std::string>& a, int l, int r, int d) {
        if (l >= r) return;
        std::swap(a[l], a[l + (r - l) / 2]);

        int lt = l, gt = r;
        int pivot = charAtI(a[l], d);
        int i = l + 1;

        while (i <= gt) {
            int t = charAtI(a[i], d);
            if      (t < pivot) { std::swap(a[lt], a[i]); lt++; i++; }
            else if (t > pivot) { std::swap(a[i], a[gt]); gt--; }
            else                { i++; }
        }

        strQuickSort(a, l, lt - 1, d);
        if (pivot != -1) strQuickSort(a, lt, gt, d + 1);
        strQuickSort(a, gt + 1, r, d);
    }

    struct Node { std::string str; int lcp; };

    struct CmpRes { int cmp; int lcp; };

    static CmpRes lcpCompare(const std::string& A, const std::string& B, int k) {
        int i = k;
        int na = (int)A.size(), nb = (int)B.size();
        while (i < na && i < nb) {
            g_charComps++;
            if (A[i] != B[i]) break;
            i++;
        }
        if (i == na && i == nb) return { 0, i };
        if (i == na)            return {-1, i };
        if (i == nb)            return { 1, i };
        g_charComps++;
        return { (A[i] < B[i]) ? -1 : 1, i };
    }

    static std::vector<Node> strMerge(std::vector<Node> P, std::vector<Node> Q) {
        std::vector<Node> R;
        R.reserve(P.size() + Q.size());
        int i = 0, j = 0;
        while (i < (int)P.size() && j < (int)Q.size()) {
            if      (P[i].lcp > Q[j].lcp) { R.push_back(P[i++]); }
            else if (P[i].lcp < Q[j].lcp) { R.push_back(Q[j++]); }
            else {
                CmpRes res = lcpCompare(P[i].str, Q[j].str, P[i].lcp);
                if (res.cmp < 0) {
                    R.push_back(P[i++]);
                    if (j < (int)Q.size()) Q[j].lcp = res.lcp;
                } else {
                    R.push_back(Q[j++]);
                    if (i < (int)P.size()) P[i].lcp = res.lcp;
                }
            }
        }
        while (i < (int)P.size()) R.push_back(P[i++]);
        while (j < (int)Q.size()) R.push_back(Q[j++]);
        return R;
    }

    static std::vector<Node> strMergeSortRec(const std::vector<std::string>& a,
                                              int l, int r)
    {
        if (l == r) return {{ a[l], 0 }};
        int m = l + (r - l) / 2;
        auto P = strMergeSortRec(a, l, m);
        auto Q = strMergeSortRec(a, m + 1, r);
        return strMerge(std::move(P), std::move(Q));
    }

    static constexpr int R_ = 256;

    static void msdSort(std::vector<std::string>& a,
                        std::vector<std::string>& aux,
                        int left, int right, int d)
    {
        if (left >= right) return;

        std::vector<int> count(R_ + 2, 0);
        for (int i = left; i <= right; i++)
            count[charAtI(a[i], d) + 2]++;

        for (int r = 0; r < R_ + 1; r++) count[r + 1] += count[r];
        std::vector<int> start = count;

        for (int i = left; i <= right; i++) {
            int c = charAtI(a[i], d);
            aux[count[c + 1]++] = a[i];
        }
        for (int i = left; i <= right; i++) a[i] = aux[i - left];

        for (int r = 0; r < R_; r++) {
            int lo = left + start[r];
            int hi = left + start[r + 1] - 1;
            if (lo < hi) msdSort(a, aux, lo, hi, d + 1);
        }
    }

    static constexpr int CUTOFF_ = 74;

    static void msdSortQ(std::vector<std::string>& a,
                         std::vector<std::string>& aux,
                         int left, int right, int d)
    {
        if (left >= right) return;

        if (right - left + 1 < CUTOFF_) {
            strQuickSort(a, left, right, d);
            return;
        }

        std::vector<int> count(R_ + 2, 0);
        for (int i = left; i <= right; i++)
            count[charAtI(a[i], d) + 2]++;

        for (int r = 0; r < R_ + 1; r++) count[r + 1] += count[r];
        std::vector<int> start = count;

        for (int i = left; i <= right; i++) {
            int c = charAtI(a[i], d);
            aux[count[c + 1]++] = a[i];
        }
        for (int i = left; i <= right; i++) a[i] = aux[i - left];

        for (int r = 0; r < R_; r++) {
            int lo = left + start[r];
            int hi = left + start[r + 1] - 1;
            if (lo < hi) msdSortQ(a, aux, lo, hi, d + 1);
        }
    }
};

long long StringSortTester::g_charComps = 0;
