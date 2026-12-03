#include "Board.h"
#include "History.h"
#include "Solver.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <future>
#include <chrono>
#include <algorithm>

const int RC216_VERIFICACAO = 2026;

static Board* gBoard = nullptr;
static History* gHistory = nullptr;
static int gCellSize = 110;
static int gTop = 105;
static std::vector<std::vector<int>> gSolution;
static std::size_t gSolutionIndex = 0;
static std::future<std::vector<std::vector<int>>> gPendingSolution;
static std::vector<int> gSolveStart;

void showScreen(const std::string& message = "") {
    cv::Mat boardImage = gBoard->render(gCellSize);
    cv::Mat screen(gTop + boardImage.rows + 55, std::max(boardImage.cols, 760), CV_8UC3,
                   cv::Scalar(250, 250, 250));
    cv::putText(screen, "RACHA CUCA - RC216-L7", cv::Point(10, 28),
                cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(20, 20, 20), 2);
    cv::putText(screen, "Clique em uma peca | S: embaralhar | ESPACO: resolver",
                cv::Point(10, 55), cv::FONT_HERSHEY_SIMPLEX, 0.42,
                cv::Scalar(30, 30, 30), 1);
    cv::putText(screen, "D: proximo | A: desfazer | R: refazer | E: exportar | I: importar | ESC: sair",
                cv::Point(10, 78), cv::FONT_HERSHEY_SIMPLEX, 0.38,
                cv::Scalar(30, 30, 30), 1);
    boardImage.copyTo(screen(cv::Rect(0, gTop, boardImage.cols, boardImage.rows)));
    cv::putText(screen, message, cv::Point(10, screen.rows - 15),
                cv::FONT_HERSHEY_SIMPLEX, 0.45, cv::Scalar(40, 70, 40), 1);
    cv::imshow("Racha Cuca", screen);
}

void onMouse(int event, int x, int y, int, void*) {
    if (event != cv::EVENT_LBUTTONDOWN || y < gTop) return;
    int col = x / gCellSize;
    int row = (y - gTop) / gCellSize;
    if (row < 0 || col < 0 || row >= gBoard->size() || col >= gBoard->size()) return;

    int pos = row * gBoard->size() + col;
    if (gBoard->moveTile(pos)) {
        gHistory->addState(gBoard->state());
        gSolution.clear();
        showScreen("Movimento realizado.");
    } else {
        showScreen("Movimento invalido: escolha uma peca vizinha do espaco vazio.");
    }
}

int main(int argc, char* argv[]) {
    std::cout << "=== RACHA CUCA - RC216-L7 ===\n";
    std::cout << "RC216_VERIFICACAO = " << RC216_VERIFICACAO << "\n";
    std::string imagePath;
    if (argc >= 2) imagePath = argv[1];
    else {
        std::cout << "Caminho da imagem: ";
        std::getline(std::cin, imagePath);
    }

    int n;
    std::cout << "Informe N (2 a 6): ";
    if (!(std::cin >> n) || n < 2 || n > 6) {
        std::cerr << "Valor de N invalido. Use um numero entre 2 e 6.\n";
        return 1;
    }

    cv::Mat image = cv::imread(imagePath);
    if (image.empty()) {
        std::cerr << "Nao foi possivel abrir a imagem: " << imagePath << "\n";
        return 1;
    }

    try {
        Board board(n, image);
        History history(board.state());
        gBoard = &board;
        gHistory = &history;

        cv::namedWindow("Racha Cuca", cv::WINDOW_AUTOSIZE);
        cv::setMouseCallback("Racha Cuca", onMouse);
        showScreen("Imagem carregada. Use S para embaralhar.");

        while (true) {
            int key = cv::waitKey(30);
            if (key == 27) break;

            if (key == 's' || key == 'S') {
                for (const auto& step : board.scramble(100)) history.addState(step);
                gSolution.clear();
                showScreen("Tabuleiro embaralhado com movimentos validos.");
            } else if (key == ' ') {
                showScreen("Calculando solucao... aguarde.");
                if (!gPendingSolution.valid()) {
                    gSolveStart = board.state();
                    gPendingSolution = std::async(std::launch::async, [start = gSolveStart, n] {
                        return Solver::solve(start, n, 100);
                    });
                }
            } else if (key == 'd' || key == 'D') {
                if (!gSolution.empty() && gSolutionIndex + 1 < gSolution.size()) {
                    ++gSolutionIndex;
                    board.setState(gSolution[gSolutionIndex]);
                    history.addState(board.state());
                    showScreen("Etapa " + std::to_string(gSolutionIndex) +
                               " de " + std::to_string(gSolution.size() - 1));
                } else if (board.isSolved()) {
                    showScreen("Quebra-cabeca resolvido!");
                }
            } else if (key == 'a' || key == 'A') {
                if (history.undo()) {
                    board.setState(history.currentState());
                    gSolution.clear();
                    showScreen("Desfez uma jogada.");
                }
            } else if (key == 'r' || key == 'R') {
                if (history.redo()) {
                    board.setState(history.currentState());
                    gSolution.clear();
                    showScreen("Refazer: avancou pelo primeiro ramo.");
                } else showScreen("Nao ha ramo de refazer selecionado.");
            } else if (key == 'e' || key == 'E') {
                showScreen(history.exportTree("historico_rc216.txt")
                           ? "Historico exportado para historico_rc216.txt."
                           : "Falha ao exportar historico.");
            } else if (key == 'i' || key == 'I') {
                if (history.importTree("historico_rc216.txt", board.state().size())) {
                    board.setState(history.currentState());
                    gSolution.clear();
                    showScreen("Historico importado.");
                } else showScreen("Nao foi possivel importar historico_rc216.txt.");
            }
            if (gPendingSolution.valid() &&
                gPendingSolution.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
                auto result = gPendingSolution.get();
                if (board.state() == gSolveStart) {
                    gSolution = std::move(result);
                    gSolutionIndex = 0;
                    showScreen(gSolution.empty() ? "Solucao nao encontrada em 5 segundos ou 100 passos."
                                                 : "Solucao encontrada. Pressione D para avancar.");
                }
            }
        }
        cv::destroyAllWindows();
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
