#ifndef LAB9_GRAPH_HPP
#define LAB9_GRAPH_HPP

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<int>>;
using AdjacencyLists = std::vector<std::vector<int>>;

template <class Number>
bool read_number(const char* prompt, Number& value)
{
    std::cout << prompt;
    std::string line;

    if (!std::getline(std::cin, line)) {
        return false;
    }

    std::istringstream input(line);
    char extra;
    return (input >> value) && !(input >> extra);
}

inline Matrix generate_graph(int n, double probability, std::mt19937& rng)
{
    Matrix matrix(n, std::vector<int>(n, 0));
    std::bernoulli_distribution has_edge(probability / 100.0);

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int edge = has_edge(rng);
            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }

    return matrix;
}

inline void print_matrix(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());

    std::cout << "\nAdjacency matrix:\n    ";

    for (int j = 0; j < n; ++j) {
        std::cout << std::setw(4) << j + 1;
    }

    std::cout << '\n';

    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(4) << i + 1;

        for (int edge : matrix[i]) {
            std::cout << std::setw(4) << edge;
        }

        std::cout << '\n';
    }
}

inline AdjacencyLists build_lists(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());
    AdjacencyLists lists(n);

    for (int vertex = 0; vertex < n; ++vertex) {
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            if (matrix[vertex][neighbor] == 1) {
                lists[vertex].push_back(neighbor);
            }
        }
    }

    return lists;
}

inline bool read_graph(Matrix& matrix, int& start)
{
    int n;
    double probability;

    if (!read_number("Enter the number of vertices: ", n) || n <= 0) {
        std::cerr << "Enter a positive integer.\n";
        return false;
    }

    if (!read_number("Enter edge probability (0-100%): ", probability) ||
        !(probability >= 0.0 && probability <= 100.0)) {
        std::cerr << "Enter a probability from 0 to 100.\n";
        return false;
    }

    auto timestamp = static_cast<std::uint64_t>(
        std::chrono::system_clock::now().time_since_epoch().count());

    std::seed_seq seed{
        static_cast<std::uint32_t>(timestamp),
        static_cast<std::uint32_t>(timestamp >> 32)
    };

    std::mt19937 rng{seed};

    std::cout << "Random seed: " << timestamp << '\n';

    matrix = generate_graph(n, probability, rng);
    print_matrix(matrix);

    if (!read_number("Enter the starting vertex: ", start) ||
        start < 1 || start > n) {
        std::cerr << "Enter a vertex from 1 to " << n << ".\n";
        return false;
    }

    --start;

    return true;
}

inline std::vector<int> bfs_matrix(const Matrix& matrix, int start)
{
    int n = static_cast<int>(matrix.size());
    std::vector<int> distance(n, -1);
    std::queue<int> queue;

    distance[start] = 0;
    queue.push(start);

    while (!queue.empty()) {
        int vertex = queue.front();
        queue.pop();

        for (int neighbor = 0; neighbor < n; ++neighbor) {
            if (matrix[vertex][neighbor] == 1 && distance[neighbor] == -1) {
                distance[neighbor] = distance[vertex] + 1;
                queue.push(neighbor);
            }
        }
    }

    return distance;
}

inline std::vector<int> bfs_lists(const AdjacencyLists& lists, int start)
{
    int n = static_cast<int>(lists.size());
    std::vector<int> distance(n, -1);
    std::queue<int> queue;

    distance[start] = 0;
    queue.push(start);

    while (!queue.empty()) {
        int vertex = queue.front();
        queue.pop();

        for (int neighbor : lists[vertex]) {
            if (distance[neighbor] == -1) {
                distance[neighbor] = distance[vertex] + 1;
                queue.push(neighbor);
            }
        }
    }

    return distance;
}

inline void print_distances(const char* title, int start,
                             const std::vector<int>& matrix_distances,
                             const std::vector<int>& list_distances)
{
    std::cout << '\n' << title << " from vertex " << start + 1 << ":\n";

    std::cout << std::setw(10) << "Vertex"
              << std::setw(12) << "Matrix"
              << std::setw(12) << "Lists" << '\n';

    for (std::size_t i = 0; i < matrix_distances.size(); ++i) {
        std::cout << std::setw(10) << i + 1
                  << std::setw(12) << matrix_distances[i]
                  << std::setw(12) << list_distances[i] << '\n';
    }
}

#endif