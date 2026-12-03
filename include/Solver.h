#pragma once
#include <vector>
#include <chrono>

class Solver {
public:
    // Retorna os estados seguintes, incluindo o estado inicial e o objetivo.
    // Retorna vetor vazio se não encontrar solução dentro do limite.
    static std::vector<std::vector<int>> solve(
        const std::vector<int>& initial, int n, int maxDepth = 100
    );

private:
    static int heuristic(const std::vector<int>& state, int n);
    static bool search(std::vector<int>& state, int n, int g, int bound,
                       int previousBlank, std::vector<std::vector<int>>& path,
                       int& nextBound, std::chrono::steady_clock::time_point deadline);
};
