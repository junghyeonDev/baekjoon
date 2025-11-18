// https://www.acmicpc.net/problem/1185
// 유럽여행
// 최소 스패닝 트리, MST
// perplexity ai 사용
// 임의의 스패닝에서 시작 정점으로 다시 돌아오는 과정에서 시작 정점과 무관히 다음이 성립함
//  1. 각 간선을 정확히 2번 방문함
//  2. 각 정점은 degree 번 방문함
// 간선 (u, v) 를 왕복하는 것은 (weight + cost_u) + (weight + cost_u) 와 동일
// 따라서 위와 같이 수정된 간선 weight 를 토대로 MST 생성 후 (MST weight 의 합) + (정점 cost 의 최솟값) 을 출력

#include <iostream>
#include <vector>
#include <algorithm>

class Edge {
public:
    int from, to, weight;
    
    Edge(int f, int t, int w) : from(f), to(t), weight(w) {}
    
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class DisjointSet {
private:
    std::vector<int> parent;
    std::vector<int> rank;

public:
    DisjointSet(int size) : parent(size + 1), rank(size + 1, 0) {
        for (int i = 1; i <= size; ++i) {
            parent[i] = i;
        }
    }

    int find(int node) {
        if (parent[node] != node) {
            parent[node] = find(parent[node]);
        }
        return parent[node];
    }

    void unionSets(int node1, int node2) {
        int rootNode1 = find(node1);
        int rootNode2 = find(node2);

        if (rootNode1 != rootNode2) {
            if (rank[rootNode1] < rank[rootNode2]) {
                parent[rootNode1] = rootNode2;
            } else if (rank[rootNode1] > rank[rootNode2]) {
                parent[rootNode2] = rootNode1;
            } else {
                parent[rootNode2] = rootNode1;
                rank[rootNode1]++;
            }
        }
    }
};

class Graph {
private:
    int numNodes;
    std::vector<Edge> edges;

public:
    Graph(int n) : numNodes(n) {}

    void addEdge(int from, int to, int weight) {
        edges.emplace_back(from, to, weight);
    }

    std::vector<Edge> createMST() {
        std::vector<Edge> mst;
        DisjointSet ds(numNodes);

        std::sort(edges.begin(), edges.end());

        for (const auto& edge : edges) {
            int rootFrom = ds.find(edge.from);
            int rootTo = ds.find(edge.to);

            if (rootFrom != rootTo) {
                mst.push_back(edge);
                ds.unionSets(rootFrom, rootTo);
            }

            if (mst.size() == numNodes - 1) {
                break;
            }
        }

        return mst;
    }
};

int main() {
    std::cin.tie(NULL);
    std::cout.tie(NULL);
    std::ios_base::sync_with_stdio(false);

    // Input the number of nodes (N) and edges (M)
    int N, M;
    std::cin >> N >> M;

    // Input the visiting fee for each node
    std::vector<int> nodeFees(N + 1);
    for (int i = 1; i <= N; i++) {
        std::cin >> nodeFees[i];
    }

    // Create graph and add edges with modified weights
    Graph graph(N);
    for (int i = 0; i < M; i++) {
        int from, to, weight;
        std::cin >> from >> to >> weight;
        int modifiedWeight = 2 * weight + nodeFees[from] + nodeFees[to];
        graph.addEdge(from, to, modifiedWeight);
    }

    // Create MST
    std::vector<Edge> mst = graph.createMST();

    // Calculate total weight of MST
    int totalWeight = 0;
    for (const auto& edge : mst) {
        totalWeight += edge.weight;
    }

    // Find minimum node fee
    int minNodeFee = *std::min_element(nodeFees.begin() + 1, nodeFees.end());

    // Print result
    std::cout << totalWeight + minNodeFee;

    return 0;
}