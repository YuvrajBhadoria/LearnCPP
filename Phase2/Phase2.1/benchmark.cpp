#include <iostream>
#include <vector>
#include <chrono>
#include <cstdint>
#include <iomanip>

constexpr size_t N = 16 * 1024 * 1024;

void benchmark(const std::vector<int>& arr, size_t stride) {
    uint64_t sum = 0;
    size_t accesses = 0;

    auto start = std::chrono::steady_clock::now();

    for (size_t i = 0; i < arr.size(); i += stride) {
        sum += arr[i];
        accesses++;
    }

    auto end = std::chrono::steady_clock::now();

    double duration =
        std::chrono::duration<double, std::nano>(end - start).count();

    double timePerAccess = duration / accesses;

    double bandwidth =
        (accesses * sizeof(int)) / duration;

    std::cout << "Stride          : " << stride << '\n';
    std::cout << "Accesses        : " << accesses << '\n';
    std::cout << "Total time      : " << duration / 1e6 << " ms\n";
    std::cout << "Time per access : " << timePerAccess << " ns\n";
    std::cout << "Bandwidth       : " << bandwidth << " GB/s\n";
    std::cout << "Sum             : " << sum << '\n';
    std::cout << "--------------------------------\n";
}

int main() {
    std::vector<int> arr(N, 1);

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "Array size: "
              << (N * sizeof(int)) / (1024 * 1024)
              << " MiB\n\n";

    benchmark(arr, 1);
    benchmark(arr, 4);
    benchmark(arr, 16);
    benchmark(arr, 64);

    return 0;
}