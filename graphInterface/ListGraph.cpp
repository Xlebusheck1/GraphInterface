#include "ListGraph.h"
#include <cassert>

ListGraph::ListGraph(int verticesCount)
    : verticesCount(verticesCount), adj(verticesCount) {
}

ListGraph::ListGraph(const IGraph& other)
    : ListGraph(other.VerticesCount()) {
    for (int from = 0; from < verticesCount; ++from) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void ListGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < verticesCount);
    assert(0 <= to && to < verticesCount);
    adj[from].push_back(to);
}

int ListGraph::VerticesCount() const {
    return verticesCount;
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    return adj[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (int from = 0; from < verticesCount; from++) {
        for (int to : adj[from]) {
            if (to == vertex) {
                result.push_back(from);
            }
        }
    }
    return result;
}