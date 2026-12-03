#include "History.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cmath>

History::History(const std::vector<int>& initial) {
    root_ = std::make_unique<HistoryNode>(initial);
    current_ = root_.get();
}

const std::vector<int>& History::currentState() const {
    return current_->state;
}

void History::addState(const std::vector<int>& state) {
    auto node = std::make_unique<HistoryNode>(state, current_);
    current_ = node.get();
    // Não apagamos os filhos antigos: os caminhos alternativos são preservados.
    current_->parent->children.push_back(std::move(node));
}

bool History::undo() {
    if (!current_->parent) return false;
    current_ = current_->parent;
    return true;
}

bool History::redo(std::size_t branch) {
    if (branch >= current_->children.size()) return false;
    current_ = current_->children[branch].get();
    return true;
}

std::size_t History::redoBranches() const {
    return current_->children.size();
}

void History::writeNode(std::ostream& out, const HistoryNode* node) {
    out << node->state.size();
    for (int v : node->state) out << ' ' << v;
    out << ' ' << node->children.size() << '\n';
    for (const auto& child : node->children) writeNode(out, child.get());
}

std::unique_ptr<HistoryNode> History::readNode(std::istream& in, HistoryNode* parent, int depth) {
    if (depth > 1000) return nullptr;
    std::size_t count, childCount;
    if (!(in >> count)) return nullptr;
    if (count < 4 || count > 36) return nullptr;
    std::vector<int> state(count);
    for (auto& v : state) if (!(in >> v)) return nullptr;
    if (!(in >> childCount)) return nullptr;
    if (childCount > 10000) return nullptr;

    auto node = std::make_unique<HistoryNode>(state, parent);
    for (std::size_t i = 0; i < childCount; ++i) {
        auto child = readNode(in, node.get(), depth + 1);
        if (!child) return nullptr;
        node->children.push_back(std::move(child));
    }
    return node;
}

bool History::exportTree(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) return false;
    out << "RC216-L7 " << 2026 << '\n';
    writeNode(out, root_.get());
    return static_cast<bool>(out);
}

bool History::importTree(const std::string& filename, std::size_t expectedSize) {
    std::ifstream in(filename);
    if (!in) return false;
    std::string format;
    int verification = 0;
    if (!(in >> format >> verification) || format != "RC216-L7" || verification != 2026)
        return false;

    // Reject oversized or malformed files before constructing the tree.
    in.seekg(0, std::ios::end);
    if (in.tellg() > 1000000) return false;
    in.seekg(0);
    in >> format >> verification;
    auto newRoot = readNode(in, nullptr);
    if (!newRoot) return false;
    in >> std::ws;
    if (!in.eof()) return false;

    const int n = static_cast<int>(std::sqrt(expectedSize));
    if (n * n != static_cast<int>(expectedSize) || n < 2 || n > 6) return false;
    std::size_t total = 0;
    auto valid = [&](auto&& self, const HistoryNode* node, const HistoryNode* parent, int depth) -> bool {
        if (++total > 10000 || depth > 10000 || node->state.size() != expectedSize) return false;
        auto sorted = node->state;
        std::sort(sorted.begin(), sorted.end());
        for (std::size_t i = 0; i < expectedSize; ++i)
            if (sorted[i] != static_cast<int>(i)) return false;
        if (parent) {
            int blank = static_cast<int>(std::find(parent->state.begin(), parent->state.end(), 0) - parent->state.begin());
            int next = static_cast<int>(std::find(node->state.begin(), node->state.end(), 0) - node->state.begin());
            if (std::abs(blank / n - next / n) + std::abs(blank % n - next % n) != 1) return false;
            auto moved = parent->state;
            std::swap(moved[blank], moved[next]);
            if (moved != node->state) return false;
        }
        for (const auto& child : node->children)
            if (!self(self, child.get(), node, depth + 1)) return false;
        return true;
    };
    if (!valid(valid, newRoot.get(), nullptr, 0)) return false;

    // O cursor importado começa na raiz; o usuário pode percorrer os ramos.
    root_ = std::move(newRoot);
    current_ = root_.get();
    return true;
}
