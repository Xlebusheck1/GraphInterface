#include "SetGraph.h"
#include <cassert>

SetGraph::SetGraph(int verticesCount)
    : verticesCount(verticesCount), adj(verticesCount) {
}

SetGraph::SetGraph(const IGraph& other)
    : SetGraph(other.VerticesCount()) {
    for (int from = 0; from < verticesCount; from++) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void SetGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < verticesCount);
    assert(0 <= to && to < verticesCount);
    adj[from].insert(to);
}

int SetGraph::VerticesCount() const {
    return verticesCount;
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    result.reserve(adj[vertex].size());
    for (int to : adj[vertex]) {
        result.push_back(to);
    }
    return result;
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (int from = 0; from < verticesCount; from++) {
        if (adj[from].count(vertex)) {
            result.push_back(from);
        }
    }
    return result;
}