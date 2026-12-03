#include "Board.h"
#include <algorithm>
#include <random>
#include <stdexcept>
#include <cstdlib>

Board::Board(int n, const cv::Mat& image) : n_(n) {
    if (n < 2 || n > 6) throw std::invalid_argument("N deve estar entre 2 e 6.");
    if (image.empty()) throw std::invalid_argument("Imagem vazia ou inválida.");

    state_.resize(n_ * n_);
    for (int i = 0; i < n_ * n_ - 1; ++i) state_[i] = i + 1;
    state_.back() = 0;

    tiles_.resize(n_ * n_);
    const int width = image.cols;
    const int height = image.rows;
    if (width < n_ || height < n_)
        throw std::invalid_argument("A imagem deve ter pelo menos N pixels em cada dimensao.");

    for (int id = 1; id < n_ * n_; ++id) {
        int row = (id - 1) / n_;
        int col = (id - 1) % n_;
        int x0 = col * width / n_;
        int x1 = (col + 1) * width / n_;
        int y0 = row * height / n_;
        int y1 = (row + 1) * height / n_;
        tiles_[id] = image(cv::Rect(x0, y0, x1 - x0, y1 - y0)).clone();
    }
}

int Board::blankPosition() const {
    auto it = std::find(state_.begin(), state_.end(), 0);
    return static_cast<int>(it - state_.begin());
}

bool Board::isSolved() const {
    for (int i = 0; i < n_ * n_ - 1; ++i)
        if (state_[i] != i + 1) return false;
    return state_.back() == 0;
}

bool Board::canMove(int tilePosition) const {
    if (tilePosition < 0 || tilePosition >= n_ * n_) return false;
    int blank = blankPosition();
    int br = blank / n_, bc = blank % n_;
    int tr = tilePosition / n_, tc = tilePosition % n_;
    return std::abs(br - tr) + std::abs(bc - tc) == 1;
}

bool Board::moveTile(int tilePosition) {
    if (!canMove(tilePosition)) return false;
    std::swap(state_[blankPosition()], state_[tilePosition]);
    return true;
}

void Board::validateState(const std::vector<int>& state) const {
    if (state.size() != static_cast<std::size_t>(n_ * n_))
        throw std::invalid_argument("Quantidade de posições inválida.");
    std::vector<int> copy = state;
    std::sort(copy.begin(), copy.end());
    for (int i = 0; i < n_ * n_; ++i)
        if (copy[i] != i) throw std::invalid_argument("Estado do tabuleiro inválido.");
}

void Board::setState(const std::vector<int>& state) {
    validateState(state);
    state_ = state;
}

std::vector<std::vector<int>> Board::scramble(int moves) {
    std::vector<std::vector<int>> steps;
    std::mt19937 rng(std::random_device{}());
    int previousBlank = -1;
    for (int k = 0; k < moves; ++k) {
        int blank = blankPosition();
        std::vector<int> options;
        int r = blank / n_, c = blank % n_;
        if (r > 0 && blank - n_ != previousBlank) options.push_back(blank - n_);
        if (r + 1 < n_ && blank + n_ != previousBlank) options.push_back(blank + n_);
        if (c > 0 && blank - 1 != previousBlank) options.push_back(blank - 1);
        if (c + 1 < n_ && blank + 1 != previousBlank) options.push_back(blank + 1);
        if (options.empty()) break;
        std::uniform_int_distribution<int> dist(0, static_cast<int>(options.size()) - 1);
        int chosen = options[dist(rng)];
        previousBlank = blank;
        std::swap(state_[blank], state_[chosen]);
        steps.push_back(state_);
    }
    return steps;
}

cv::Mat Board::render(int cellSize) const {
    cv::Mat canvas(n_ * cellSize, n_ * cellSize, CV_8UC3, cv::Scalar(245, 245, 245));
    for (int pos = 0; pos < n_ * n_; ++pos) {
        int value = state_[pos];
        int x = (pos % n_) * cellSize;
        int y = (pos / n_) * cellSize;
        cv::Rect area(x, y, cellSize, cellSize);

        if (value != 0) {
            cv::Mat resized;
            cv::resize(tiles_[value], resized, cv::Size(cellSize, cellSize));
            resized.copyTo(canvas(area));
            cv::putText(canvas, std::to_string(value), cv::Point(x + 7, y + 23),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 0, 0), 2);
        }
        cv::rectangle(canvas, area, cv::Scalar(40, 40, 40), 2);
    }
    return canvas;
}
