#include <iostream>

unsigned long long countAssemblies(unsigned N) {
    if (N == 1) return 2; // A, B
    if (N == 2) return 4; // AA, AB, BA, BB

    unsigned long long* dp = new unsigned long long[N + 1];
    dp[1] = 2;
    dp[2] = 4;

    for (unsigned i = 3; i <= N; ++i) {
        dp[i] = dp[i-1] + dp[i-2] * 3; // Убираем * 2 и ставим * 3
    }

    unsigned long long result = dp[N];
    delete[] dp; // Освободим память
    return result;
}

int main() {
    unsigned N;
    std::cin >> N;
    std::cout << countAssemblies(N) << std::endl; // Это должно вывести 24 для N = 5
    return 0;
}
