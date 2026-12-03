#pragma once
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

class Board {
public:
    Board(int n, const cv::Mat& image);

    int size() const { return n_; }
    const std::vector<int>& state() const { return state_; }
    int blankPosition() const;
    bool isSolved() const;
    bool canMove(int tilePosition) const;
    bool moveTile(int tilePosition);
    void setState(const std::vector<int>& state);
    std::vector<std::vector<int>> scramble(int moves = 100);
    cv::Mat render(int cellSize = 120) const;

private:
    int n_;
    std::vector<int> state_;
    std::vector<cv::Mat> tiles_; // índice 0 é o espaço vazio

    void validateState(const std::vector<int>& state) const;
};
