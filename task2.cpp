#include "graph.hpp"

#include <exception>
#include <stdexcept>

void dfs_matrix_visit(const Matrix& matrix, int vertex,
                      std::vector<int>& distance, bool improve)
{
    int n = static_cast<int>(matrix.size());

    for (int neighbor = 0; neighbor < n; ++neighbor) {
        if (matrix[vertex][neighbor] == 0) {
            continue;
        }

        int new_distance = distance[vertex] + 1;

        if (distance[neighbor] == -1 ||
            (improve && new_distance < distance[neighbor])) {
            distance[neighbor] = new_distance;
            dfs_matrix_visit(matrix, neighbor, distance, improve);
        }
    }
}

std::vector<int> dfs_matrix(const Matrix& matrix, int start, bool improve)
{
    std::vector<int> distance(matrix.size(), -1);
    distance[start] = 0;

    dfs_matrix_visit(matrix, start, distance, improve);

    return distance;
}

void dfs_lists_visit(const AdjacencyLists& lists, int vertex,
                     std::vector<int>& distance, bool improve)
{
    for (int neighbor : lists[vertex]) {
        int new_distance = distance[vertex] + 1;

        if (distance[neighbor] == -1 ||
            (improve && new_distance < distance[neighbor])) {
            distance[neighbor] = new_distance;
            dfs_lists_visit(lists, neighbor, distance, improve);
        }
    }
}

std::vector<int> dfs_lists(const AdjacencyLists& lists, int start, bool improve)
{
    std::vector<int> distance(lists.size(), -1);
    distance[start] = 0;

    dfs_lists_visit(lists, start, distance, improve);

    return distance;
}

void print_comparison(const char* title, const std::vector<int>& bfs,
                      const std::vector<int>& first,
                      const std::vector<int>& corrected)
{
    std::cout << '\n' << title << ":\n";

    std::cout << std::setw(10) << "Vertex"
              << std::setw(10) << "BFS"
              << std::setw(15) << "DFS first"
              << std::setw(16) << "DFS corrected" << '\n';

    for (std::size_t i = 0; i < bfs.size(); ++i) {
        std::cout << std::setw(10) << i + 1
                  << std::setw(10) << bfs[i]
                  << std::setw(15) << first[i]
                  << std::setw(16) << corrected[i] << '\n';
    }
}

int main()
{
    try {
        Matrix matrix;
        int start;

        if (!read_graph(matrix, start)) {
            return 1;
        }

        AdjacencyLists lists = build_lists(matrix);

        auto bfs_m = bfs_matrix(matrix, start);
        auto bfs_l = bfs_lists(lists, start);

        auto dfs_m = dfs_matrix(matrix, start, false);
        auto dfs_l = dfs_lists(lists, start, false);

        auto corrected_m = dfs_matrix(matrix, start, true);
        auto corrected_l = dfs_lists(lists, start, true);

        if (bfs_m != bfs_l || dfs_m != dfs_l ||
            corrected_m != bfs_m || corrected_l != bfs_m) {
            throw std::logic_error("Unexpected distance mismatch.");
        }

        print_comparison("Distances by adjacency matrix",
                         bfs_m, dfs_m, corrected_m);

        print_comparison("Distances by adjacency lists",
                         bfs_l, dfs_l, corrected_l);

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}