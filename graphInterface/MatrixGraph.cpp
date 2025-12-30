#include "MatrixGraph.h"
#include <cassert>

MatrixGraph::MatrixGraph(int verticesCount)
    : verticesCount(verticesCount),
    matrix(verticesCount, std::vector<bool>(verticesCount, false)) {
}

MatrixGraph::MatrixGraph(const IGraph& other)
    : MatrixGraph(other.VerticesCount()) {
    for (int from = 0; from < verticesCount; from++) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void MatrixGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < verticesCount);
    assert(0 <= to && to < verticesCount);
    matrix[from][to] = true;
}

int MatrixGraph::VerticesCount() const {
    return verticesCount;
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (int to = 0; to < verticesCount; to++) {
        if (matrix[vertex][to]) {
            result.push_back(to);
        }
    }
    return result;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (int from = 0; from < verticesCount; from++) {
        if (matrix[from][vertex]) {
            result.push_back(from);
        }
    }
    return result;
}