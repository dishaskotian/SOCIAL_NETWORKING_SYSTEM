#include <iostream>
#include <map>
#include <list>
#include <queue>
#include <stack>
#include <string>
using namespace std;

class SocialNetwork {
    map<string, list<string>> adj; 

public:
    // Add new user
    void addUser(string user) {
        if (adj.find(user) == adj.end()) {
            adj[user] = list<string>();
            cout << "User " << user << " added successfully.\n";
        } else {
            cout << "User already exists!\n";
        }
    }

    // Add friendship 
    void addFriendship(string u, string v) {
        if (adj.find(u) == adj.end() || adj.find(v) == adj.end()) {
            cout << "Both users must exist in the network!\n";
            return;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
        cout << "Friendship added between " << u << " and " << v << ".\n";
    }

    // Display network
    void displayNetwork() {
        cout << "\n--- Social Network ---\n";
        for (auto &pair : adj) {
            cout << pair.first << " -> ";
            for (auto &friendName : pair.second) {
                cout << friendName << " ";
            }
            cout << endl;
        }
    }

    // BFS Traversal
    void BFS(string start) {
        if (adj.find(start) == adj.end()) {
            cout << "User does not exist!\n";
            return;
        }
        map<string, bool> visited;
        queue<string> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS starting from " << start << ": ";
        while (!q.empty()) {
            string u = q.front();
            q.pop();
            cout << u << " ";

            for (auto &neighbor : adj[u]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        cout << endl;
    }

    // DFS Traversal
    void DFSUtil(string u, map<string, bool> &visited) {
        visited[u] = true;
        cout << u << " ";
        for (auto &neighbor : adj[u]) {
            if (!visited[neighbor]) {
                DFSUtil(neighbor, visited);
            }
        }
    }

    void DFS(string start) {
        if (adj.find(start) == adj.end()) {
            cout << "User does not exist!\n";
            return;
        }
        map<string, bool> visited;
        cout << "DFS starting from " << start << ": ";
        DFSUtil(start, visited);
        cout << endl;
    }
};

int main() {
    SocialNetwork sn;
    int choice;
    string user1, user2;

    while (true) {
        cout << "\n--- Social Networking System ---\n";
        cout << "1. Add User\n";
        cout << "2. Add Friendship\n";
        cout << "3. Display Network\n";
        cout << "4. BFS Traversal\n";
        cout << "5. DFS Traversal\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter username: ";
            cin >> user1;
            sn.addUser(user1);
            break;
        case 2:
            cout << "Enter first user: ";
            cin >> user1;
            cout << "Enter second user: ";
            cin >> user2;
            sn.addFriendship(user1, user2);
            break;
        case 3:
            sn.displayNetwork();
            break;
        case 4:
            cout << "Enter starting user for BFS: ";
            cin >> user1;
            sn.BFS(user1);
            break;
        case 5:
            cout << "Enter starting user for DFS: ";
            cin >> user1;
            sn.DFS(user1);
            break;
        case 6:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
