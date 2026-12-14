#include "graph.hpp"

#include <exception>
#include <stdexcept>

int main()
{
    try {
        Matrix matrix;
        int start;

        if (!read_graph(matrix, start)) {
            return 1;
        }

        AdjacencyLists lists = build_lists(matrix);

        auto matrix_distances = bfs_matrix(matrix, start);
        auto list_distances = bfs_lists(lists, start);

        if (matrix_distances != list_distances) {
            throw std::logic_error("The BFS distances differ.");
        }

        print_distances("BFS distances", start, matrix_distances, list_distances);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}