#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int N; // Number of cities

int finalCost = INT_MAX;
vector<int> finalPath;

// Function to solve TSP using Branch and Bound
void tsp(vector<vector<int>>& graph,
         vector<bool>& visited,
         int currPos,
         int count,
         int currCost,
         vector<int>& path) {

    // If all cities visited and return path exists
    if (count == N && graph[currPos][0]) {

        int totalCost = currCost + graph[currPos][0];

        if (totalCost < finalCost) {
            finalCost = totalCost;

            finalPath = path;
            finalPath.push_back(0); // Return to source
        }

        return;
    }

    // Try all cities
    for (int i = 0; i < N; i++) {

        if (!visited[i] && graph[currPos][i]) {

            int newCost = currCost + graph[currPos][i];

            // Bound condition
            if (newCost < finalCost) {

                visited[i] = true;
                path.push_back(i);

                tsp(graph, visited, i,
                    count + 1,
                    newCost,
                    path);

                // Backtracking
                visited[i] = false;
                path.pop_back();
            }
        }
    }
}

int main() {

    vector<vector<int>> graph = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    N = graph.size();

    vector<bool> visited(N, false);

    vector<int> path;

    visited[0] = true;
    path.push_back(0);

    tsp(graph, visited, 0, 1, 0, path);

    cout << "Minimum Cost: " << finalCost << endl;

    cout << "Optimal Path: ";
    for (int city : finalPath) {
        cout << city << " ";
    }

    cout << endl;

    return 0;
}