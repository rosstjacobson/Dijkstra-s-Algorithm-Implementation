#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>
#include <algorithm>

using namespace std;


// Define the graph using an adjacency list
unordered_map<string, vector<pair<string, int>>> graph;

// Example graph hardcoded with weights of paths
void buildGraph() {
    graph["A"] = { {"B", 4}, {"C", 2} };
    graph["B"] = { {"A", 4}, {"C", 1}, {"D", 5} };
    graph["C"] = { {"A", 2}, {"B", 1}, {"D", 8}, {"E", 10} };
    graph["D"] = { {"B", 5}, {"C", 8}, {"E", 2}, {"Z", 6} };
    graph["E"] = { {"C", 10}, {"D", 2}, {"Z", 3} };
    graph["Z"] = {};
}

// Algorithm implementation
void dijkstra(const string& start, const string& end) {
    unordered_map<string, int> distance;
    unordered_map<string, string> previous;
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;

    // Initialize all distances to infinity
    for (const auto& node : graph) {
        distance[node.first] = INT_MAX;
    }

    // Start node has distance 0
    distance[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [currentDist, currentNode] = pq.top();
        pq.pop();

        // Skip if there is already a shorter path
        if (currentDist > distance[currentNode]) continue;

        for (const auto& [neighbor, weight] : graph[currentNode]) {
            int newDist = currentDist + weight;
            if (newDist < distance[neighbor]) {
                distance[neighbor] = newDist;
                previous[neighbor] = currentNode;
                pq.push({newDist, neighbor});
            }
        }
    }

    // Output result
    if (distance[end] == INT_MAX) {
        cout << "No path found from " << start << " to " << end << "." << endl;
    } else {
        cout << "Shortest distance from " << start << " to " << end << ": " << distance[end] << endl;
        
        // Reconstruct path
        vector<string> path;
        for (string at = end; at != ""; at = previous[at]) {
            path.push_back(at);
            if (at == start) break;
        }

        reverse(path.begin(), path.end());

        cout << "Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
}




int main() {
    buildGraph();

    string startNode, endNode;
    cout << "Enter the starting node: ";
    cin >> startNode;
    cout << "Enter the ending node: ";
    cin >> endNode;

    // Check if nodes exist in the graph
    if (graph.find(startNode) == graph.end() || graph.find(endNode) == graph.end()) {
        cout << "One or both of the nodes do not exist in the graph." << endl;
        return 1;
    }

    dijkstra(startNode, endNode);

    return 0;
}