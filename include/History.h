#pragma once
#include <memory>
#include <vector>
#include <string>
#include <iosfwd>
#include <cstddef>

struct HistoryNode {
    std::vector<int> state;
    HistoryNode* parent = nullptr;
    std::vector<std::unique_ptr<HistoryNode>> children;
    explicit HistoryNode(const std::vector<int>& s, HistoryNode* p = nullptr)
        : state(s), parent(p) {}
};

class History {
public:
    explicit History(const std::vector<int>& initial);
    const std::vector<int>& currentState() const;
    void addState(const std::vector<int>& state);
    bool undo();
    bool redo(std::size_t branch = 0);
    std::size_t redoBranches() const;
    bool exportTree(const std::string& filename) const;
    bool importTree(const std::string& filename, std::size_t expectedSize);

private:
    std::unique_ptr<HistoryNode> root_;
    HistoryNode* current_;
    static void writeNode(std::ostream& out, const HistoryNode* node);
    static std::unique_ptr<HistoryNode> readNode(std::istream& in, HistoryNode* parent, int depth = 0);
};
