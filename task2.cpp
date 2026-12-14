#include "graph.hpp"

#include <chrono>
#include <exception>
#include <stdexcept>

void dfs_matrix_visit(const Matrix& matrix, int vertex,
                      std::vector<int>& distance)
{
    int n = static_cast<int>(matrix.size());

    for (int neighbor = 0; neighbor < n; ++neighbor) {
        if (matrix[vertex][neighbor] == 1) {
            int new_distance = distance[vertex] + 1;

            if (distance[neighbor] == -1 ||
                new_distance < distance[neighbor]) {
                distance[neighbor] = new_distance;
                dfs_matrix_visit(matrix, neighbor, distance);
            }
        }
    }
}

std::vector<int> dfs_matrix(const Matrix& matrix, int start)
{
    std::vector<int> distance(matrix.size(), -1);
    distance[start] = 0;

    dfs_matrix_visit(matrix, start, distance);

    return distance;
}

void dfs_lists_visit(const AdjacencyLists& lists, int vertex,
                     std::vector<int>& distance)
{
    for (int neighbor : lists[vertex]) {
        int new_distance = distance[vertex] + 1;

        if (distance[neighbor] == -1 ||
            new_distance < distance[neighbor]) {
            distance[neighbor] = new_distance;
            dfs_lists_visit(lists, neighbor, distance);
        }
    }
}

std::vector<int> dfs_lists(const AdjacencyLists& lists, int start)
{
    std::vector<int> distance(lists.size(), -1);
    distance[start] = 0;

    dfs_lists_visit(lists, start, distance);

    return distance;
}

using Search = std::vector<int> (*)(const std::vector<std::vector<int>>&, int);

struct TimingRow {
    int vertices;
    double bfs_ms;
    double dfs_ms;
};

double measure_search(Search search, const std::vector<std::vector<int>>& graph,
                      const std::vector<int>& expected)
{
    auto begin = std::chrono::steady_clock::now();
    auto distance = search(graph, 0);
    auto end = std::chrono::steady_clock::now();

    if (distance != expected) {
        throw std::logic_error("The distances differ.");
    }

    return std::chrono::duration<double, std::milli>(end - begin).count();
}

TimingRow compare_algorithms(const std::vector<std::vector<int>>& graph,
                             Search bfs, Search dfs,
                             const std::vector<int>& expected, int runs)
{
    double bfs_time = 0.0;
    double dfs_time = 0.0;

    for (int i = 0; i < runs; ++i) {
        if (i % 2 == 0) {
            bfs_time += measure_search(bfs, graph, expected);
            dfs_time += measure_search(dfs, graph, expected);
        } else {
            dfs_time += measure_search(dfs, graph, expected);
            bfs_time += measure_search(bfs, graph, expected);
        }
    }

    return {static_cast<int>(graph.size()), bfs_time / runs, dfs_time / runs};
}

void print_table(const char* title, int probability, int runs,
                 const std::vector<TimingRow>& rows)
{
    std::cout << '\n' << title << ", edge probability " << probability << "%\n";
    std::cout << "Average time over " << runs << " runs, milliseconds\n";

    std::cout << std::setw(10) << "Vertices"
              << std::setw(14) << "BFS, ms"
              << std::setw(14) << "DFS, ms" << '\n';

    std::cout << std::fixed << std::setprecision(4);

    for (const TimingRow& row : rows) {
        std::cout << std::setw(10) << row.vertices
                  << std::setw(14) << row.bfs_ms
                  << std::setw(14) << row.dfs_ms << '\n';
    }
}

void benchmark()
{
    constexpr int runs = 5;
    const int probabilities[] = {20, 80};
    const int sizes[] = {50, 100, 200, 400};

    for (int probability : probabilities) {
        std::mt19937 rng{9};
        std::vector<TimingRow> matrix_times;
        std::vector<TimingRow> list_times;

        for (int n : sizes) {
            Matrix matrix = generate_graph(n, probability, rng);
            AdjacencyLists lists = build_lists(matrix);
            auto expected = bfs_matrix(matrix, 0);

            matrix_times.push_back(compare_algorithms(
                matrix, bfs_matrix, dfs_matrix, expected, runs));

            list_times.push_back(compare_algorithms(
                lists, bfs_lists, dfs_lists, expected, runs));
        }

        print_table("Adjacency matrix", probability, runs, matrix_times);
        print_table("Adjacency lists", probability, runs, list_times);
    }

    std::cout << "\nBFS and DFS distances matched on all graphs.\n";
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

        auto matrix_distances = dfs_matrix(matrix, start);
        auto list_distances = dfs_lists(lists, start);

        auto expected = bfs_matrix(matrix, start);

        if (matrix_distances != expected || list_distances != expected ||
            bfs_lists(lists, start) != expected) {
            throw std::logic_error("The distances differ.");
        }

        print_distances("DFS distances", start, matrix_distances, list_distances);
        std::cout << "\nBFS and DFS distances matched.\n";

        benchmark();
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}