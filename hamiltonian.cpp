#include <iostream>
#include <vector>
#include <stack>
using namespace std;

struct State {
    int vertex;
    vector<int> path;
    vector<bool> visited;
};

bool hamiltonianPath(vector<vector<int>>& graph, int V) {

    // Try every vertex as starting point
    for (int start = 0; start < V; start++) {

        stack<State> st;

        State initial;
        initial.vertex = start;
        initial.path.push_back(start);
        initial.visited = vector<bool>(V, false);
        initial.visited[start] = true;

        st.push(initial);

        while (!st.empty()) {

            State curr = st.top();
            st.pop();

            // If all vertices included
            if (curr.path.size() == V) {
                cout << "Hamiltonian Path Exists:\n";

                for (int v : curr.path) {
                    cout << v << " ";
                }
                cout << endl;

                return true;
            }

            // Try all adjacent vertices
            for (int next = 0; next < V; next++) {

                if (graph[curr.vertex][next] == 1 &&
                    !curr.visited[next]) {

                    State newState;

                    newState.vertex = next;
                    newState.path = curr.path;
                    newState.path.push_back(next);

                    newState.visited = curr.visited;
                    newState.visited[next] = true;

                    st.push(newState);
                }
            }
        }
    }

    cout << "Hamiltonian Path does not exist\n";
    return false;
}

int main() {

    int V = 5;

    vector<vector<int>> graph = {
        {0,1,1,0,0},
        {1,0,1,1,0},
        {1,1,0,1,1},
        {0,1,1,0,1},
        {0,0,1,1,0}
    };

    hamiltonianPath(graph, V);

    return 0;
}