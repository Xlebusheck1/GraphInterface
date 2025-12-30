#include "ArcGraph.h"
#include <cassert>

ArcGraph::ArcGraph(int verticesCount)
    : verticesCount(verticesCount) {
}

ArcGraph::ArcGraph(const IGraph& other)
    : ArcGraph(other.VerticesCount()) {
    for (int from = 0; from < verticesCount; from++) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void ArcGraph::AddEdge(int from, int to) {
    assert(0 <= from && from < verticesCount);
    assert(0 <= to && to < verticesCount);
    edges.emplace_back(from, to);
}

int ArcGraph::VerticesCount() const {
    return verticesCount;
}

std::vector<int> ArcGraph::GetNextVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (auto& e : edges) {
        if (e.first == vertex) {
            result.push_back(e.second);
        }
    }
    return result;
}

std::vector<int> ArcGraph::GetPrevVertices(int vertex) const {
    assert(0 <= vertex && vertex < verticesCount);
    std::vector<int> result;
    for (auto& e : edges) {
        if (e.second == vertex) {
            result.push_back(e.first);
        }
    }
    return result;
}