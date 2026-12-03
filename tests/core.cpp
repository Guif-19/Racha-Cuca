#include "Board.h"
#include "History.h"
#include "Solver.h"
#include <opencv2/opencv.hpp>
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <fstream>

int main() {
    cv::Mat image(9, 11, CV_8UC3, cv::Scalar(20, 60, 100));
    Board board(3, image);
    assert(board.isSolved());
    assert(board.moveTile(7));
    assert(!board.isSolved());
    auto solution = Solver::solve(board.state(), 3);
    assert(solution.size() == 2 && solution.front() == board.state());
    assert(solution.back() == std::vector<int>({1,2,3,4,5,6,7,8,0}));

    History history(solution.back());
    history.addState(board.state());
    assert(history.undo());
    assert(history.redo());
    assert(history.exportTree("test_history.txt"));
    History imported(solution.back());
    assert(imported.importTree("test_history.txt", 9));
    assert(imported.redo() && imported.currentState() == board.state());

    std::ofstream bad("test_bad_history.txt");
    bad << "RC216-L7 2026\n9 1 2 3 4 5 6 7 8 0 1\n"
           "9 1 2 3 4 5 6 8 7 0 0\n";
    bad.close();
    assert(!imported.importTree("test_bad_history.txt", 9));
    board.setState(solution.back());
    auto steps = board.scramble(10);
    assert(!steps.empty());
    History scrambleHistory(solution.back());
    for (const auto& step : steps) scrambleHistory.addState(step);
    assert(scrambleHistory.exportTree("test_history.txt"));
    assert(imported.importTree("test_history.txt", 9));
}
