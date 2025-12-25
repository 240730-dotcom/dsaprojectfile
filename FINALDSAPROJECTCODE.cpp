#include <iostream>
#include <climits>
#include <string>
using namespace std;

// ===== ROAD CLASS =====
class Road {
public:
    int dest;
    int weight;
    Road* next;
    Road(int d, int w) {
        dest = d;
        weight = w;
        next = NULL; 
    }
};

// ===== INTERSECTION / CITY CLASS =====
class Intersection {
public:
    string name;
    Road* head;
    Intersection() {
        name = "";
        head = NULL;
    }
};

// ===== GRAPH CLASS =====
class Graph {
public: 
    int numVertices;
    Intersection* intersections;

private:
    int minDistance(int dist[], bool visited[]) {
        int min = INT_MAX, index = -1;
        for(int i = 0; i < numVertices; i++) {
            if(!visited[i] && dist[i] <= min) {
                min = dist[i];
                index = i;
            }
        }
        return index;
    }

public:
    Graph(int n) {
        numVertices = n;
        intersections = new Intersection[n];
    }

    void setIntersectionName(int i, string name) {
        intersections[i].name = name;
    }

    void addRoad(int src, int dest, int weight) {
        Road* r = new Road(dest, weight);
        r->next = intersections[src].head;
        intersections[src].head = r;
    }

    void printGraph() {
        cout << "\nRoad Traffic Network:\n";
        for(int i = 0; i < numVertices; i++) {
            cout << intersections[i].name << " -> ";
            Road* temp = intersections[i].head;
            while(temp) {
                cout << "(" << intersections[temp->dest].name << ", " 
                     << temp->weight << " km) ";
                temp = temp->next;
            }
            cout << endl;
        }
    }

    void BFS(int start) {
        bool visited[numVertices];
        for(int i=0;i<numVertices;i++) visited[i]=false;

        int queue[numVertices];
        int front = 0, rear = 0;
        visited[start] = true;
        queue[rear++] = start;

        cout << "\nReachable Intersections:\n";
        while(front < rear) {
            int v = queue[front++];
            cout << intersections[v].name << " ";
            Road* temp = intersections[v].head;
            while(temp) {
                if(!visited[temp->dest]) {
                    visited[temp->dest] = true;
                    queue[rear++] = temp->dest;
                }
                temp = temp->next;
            }
        }
        cout << endl;
    }

    void dijkstraSingle(int src, int dest) {
        int dist[numVertices];
        int parent[numVertices];
        bool visited[numVertices];

        for(int i = 0; i < numVertices; i++) {
            dist[i] = INT_MAX;
            visited[i] = false;
            parent[i] = -1;
        }
        dist[src] = 0;

        for(int i = 0; i < numVertices - 1; i++) {
            int u = minDistance(dist, visited);
            if(u == -1) break;
            visited[u] = true;

            Road* temp = intersections[u].head;
            while(temp) {
                int v = temp->dest;
                if(!visited[v] && dist[u] + temp->weight < dist[v]) {
                    dist[v] = dist[u] + temp->weight;
                    parent[v] = u;
                }
                temp = temp->next;
            }
        }

        if(dist[dest] == INT_MAX) {
            cout << "Destination unreachable from " << intersections[src].name << endl;
            return;
        }

        cout << "Shortest path from " << intersections[src].name 
             << " to " << intersections[dest].name << ":\n";

        int path[20], count = 0, cur = dest;
        while(cur != -1) {
            path[count++] = cur;
            cur = parent[cur];
        }
        for(int i = count-1; i >= 0; i--) {
            cout << intersections[path[i]].name;
            if(i != 0) cout << " -> ";
        }
        cout << "\nTotal distance: " << dist[dest] << " km\n";
    }

    void increaseTraffic(int src, int dest, int extra) {
        Road* temp = intersections[src].head;
        while(temp) {
            if(temp->dest == dest) {
                temp->weight += extra;
                cout << "Traffic increased on road " 
                     << intersections[src].name << " -> " 
                     << intersections[dest].name 
                     << " by " << extra << " km.\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Road not found.\n";
    }

    int getNumVertices() { return numVertices; }
};

// ===== TRAFFIC SYSTEM =====
class TrafficSystem {
private:
    Graph* graph;
    int n;
    bool initialized; 
public:
    TrafficSystem() {
        graph = NULL;
        n = 0;
        initialized = false;
    }

    void addIntersections() {
        cout << "Enter number of intersections: ";
        cin >> n;
        if(n <= 0) {
            cout << "Invalid number of intersections!\n";
            return;
        }
        graph = new Graph(n);
        cin.ignore();
        for(int i = 0; i < n; i++) {
            string name;
            cout << "Enter name of intersection " << i << ": ";
            getline(cin, name);
            graph->setIntersectionName(i, name);
        }
        initialized = true;
    }

    void addRoads() {
        if(!initialized) {
            cout << "Please add intersections first!\n";
            return;
        }

        // Display all intersections with indices
        cout << "\nCurrent Intersections:\n";
        for(int i = 0; i < n; i++) {
            cout << i << ": " << graph->intersections[i].name << endl;
        }

        char ch;
        do {
            int s, d, w;
            cout << "Add road? (y/n): ";
            cin >> ch;
            if(ch == 'y') {
                cout << "Enter Source Index, Destination Index, Distance: ";
                cin >> s >> d >> w;
                if(s < 0 || s >= n || d < 0 || d >= n) {
                    cout << "Invalid source/destination index. Try again.\n";
                    continue;
                }
                graph->addRoad(s, d, w);
            }
        } while(ch == 'y');
    }

    void menu() {
        int choice;
        do {
            cout << "\n=== Traffic Menu ===";
            cout << "\n1. Add Intersections";
            cout << "\n2. Add Roads";
            cout << "\n3. Display Network";
            cout << "\n4. Show Reachable Intersections (BFS)";
            cout << "\n5. Shortest Path to Destination";
            cout << "\n6. Simulate Traffic Congestion";
            cout << "\n0. Exit\nChoice: ";
            cin >> choice;

            if(choice == 1) addIntersections();
            else if(choice == 2) addRoads();
            else if(choice == 3) {
                if(!initialized) cout << "Add intersections first!\n";
                else graph->printGraph();
            }
            else if(choice == 4) {
                if(!initialized) { cout << "Add intersections first!\n"; continue; }
                int s; 
                cout << "Enter starting intersection index: ";
                cin >> s;
                if(s < 0 || s >= graph->getNumVertices()) {
                    cout << "Invalid intersection index!\n";
                    continue;
                }
                graph->BFS(s);
            }
            else if(choice == 5) {
                if(!initialized) { cout << "Add intersections first!\n"; continue; }
                int s, d; 
                cout << "Enter Source Index: ";
                cin >> s;
                cout << "Enter Destination Index: ";
                cin >> d;
                if(s < 0 || s >= n || d < 0 || d >= n) {
                    cout << "Invalid source/destination index!\n";
                    continue;
                }
                graph->dijkstraSingle(s, d);
            }
            else if(choice == 6) {
                if(!initialized) { cout << "Add intersections first!\n"; continue; }
                int s, d, extra;
                cout << "Enter Source Index, Destination Index, Extra Traffic: ";
                cin >> s >> d >> extra;
                if(s < 0 || s >= n || d < 0 || d >= n) {
                    cout << "Invalid source/destination index!\n";
                    continue;
                }
                graph->increaseTraffic(s, d, extra);
            }
        } while(choice != 0);
    }
};

// ===== MAIN =====
int main() {
    TrafficSystem ts;
    ts.menu(); // Menu is shown 
    return 0;
}

