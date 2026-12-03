#include "Solver.h"
#include <algorithm>
#include <climits>
#include <cstdlib>

int Solver::heuristic(const std::vector<int>& state, int n) {
    int distance = 0;
    for (int pos = 0; pos < n * n; ++pos) {
        int value = state[pos];
        if (value == 0) continue;
        int goal = value - 1;
        distance += std::abs(pos / n - goal / n) + std::abs(pos % n - goal % n);
    }
    return distance;
}

bool Solver::search(std::vector<int>& state, int n, int g, int bound,
                    int previousBlank, std::vector<std::vector<int>>& path,
                    int& nextBound, std::chrono::steady_clock::time_point deadline) {
    if (std::chrono::steady_clock::now() >= deadline) return false;
    int h = heuristic(state, n);
    int f = g + h;
    if (f > bound) {
        nextBound = std::min(nextBound, f);
        return false;
    }
    if (h == 0) return true;

    int blank = static_cast<int>(std::find(state.begin(), state.end(), 0) - state.begin());
    int r = blank / n, c = blank % n;
    std::vector<int> moves;
    if (r > 0) moves.push_back(blank - n);
    if (r + 1 < n) moves.push_back(blank + n);
    if (c > 0) moves.push_back(blank - 1);
    if (c + 1 < n) moves.push_back(blank + 1);

    for (int next : moves) {
        if (next == previousBlank) continue;
        std::swap(state[blank], state[next]);
        path.push_back(state);
        if (search(state, n, g + 1, bound, blank, path, nextBound, deadline)) return true;
        path.pop_back();
        std::swap(state[blank], state[next]);
    }
    return false;
}

std::vector<std::vector<int>> Solver::solve(
    const std::vector<int>& initial, int n, int maxDepth) {
    std::vector<int> state = initial;
    std::vector<std::vector<int>> path;
    path.push_back(initial);

    int bound = heuristic(state, n);
    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (bound <= maxDepth) {
        if (std::chrono::steady_clock::now() >= deadline) break;
        int nextBound = INT_MAX;
        if (search(state, n, 0, bound, -1, path, nextBound, deadline)) return path;
        if (nextBound == INT_MAX) break;
        bound = nextBound;
    }
    return {};
}
