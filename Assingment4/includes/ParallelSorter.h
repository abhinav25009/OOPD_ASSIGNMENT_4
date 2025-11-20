#ifndef PARALLELSORTER_H
#define PARALLELSORTER_H

#include <vector>
#include <thread>
#include <functional>
#include <chrono>
#include <iostream>

class ParallelSorter {
private:
    template<typename T, typename Compare>
    static void merge(std::vector<T> &a, int L, int M, int R, Compare cmp)
    {
        std::vector<T> temp(R-L+1);
        int i=L, j=M+1, k=0;

        while (i<=M && j<=R)
            temp[k++] = cmp(a[i], a[j]) ? a[i++] : a[j++];

        while (i<=M) temp[k++] = a[i++];
        while (j<=R) temp[k++] = a[j++];

        for (int x=0; x<k; x++)
            a[L+x] = temp[x];
    }

    template<typename T, typename Compare>
    static void msort(std::vector<T> &a, int L, int R, Compare cmp)
    {
        if (L >= R) return;
        int M = (L+R)/2;
        msort(a, L, M, cmp);
        msort(a, M+1, R, cmp);
        merge(a, L, M, R, cmp);
    }

public:
    template<typename T, typename Compare>
    static void sort(std::vector<T> &arr, Compare cmp)
    {
        if (arr.size() < 2) return;

        int mid = arr.size() / 2;

        auto left = [&]() {
            auto s = std::chrono::high_resolution_clock::now();
            msort(arr, 0, mid - 1, cmp);
            auto e = std::chrono::high_resolution_clock::now();
            std::cout << "Thread 1: "
                      << std::chrono::duration_cast<std::chrono::milliseconds>(e - s).count()
                      << " ms\n";
        };

        auto right = [&]() {
            auto s = std::chrono::high_resolution_clock::now();
            msort(arr, mid, arr.size() - 1, cmp);
            auto e = std::chrono::high_resolution_clock::now();
            std::cout << "Thread 2: "
                      << std::chrono::duration_cast<std::chrono::milliseconds>(e - s).count()
                      << " ms\n";
        };

        std::thread t1(left);
        std::thread t2(right);
        t1.join();
        t2.join();

        merge(arr, 0, mid - 1, arr.size() - 1, cmp);
    }
};

#endif
