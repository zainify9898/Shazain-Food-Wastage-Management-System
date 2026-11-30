// ============================================================
// DeliveryGraph.h — Delivery network as a GRAPH + DIJKSTRA
// DSA used : Graph (adjacency matrix) + Dijkstra's algorithm
//   Shortest path ........... O(N^2) with N = 6 locations
// Why a graph? Donation pickups and deliveries happen between
// fixed places (canteen, bakery, restaurant, community center,
// food bank, shelter). The roads between them have distances,
// so the cheapest delivery route is a shortest-path problem —
// exactly what Dijkstra's algorithm solves. Greedy choice:
// at every step, settle the unvisited place with the smallest
// known distance; once a place is settled its distance is final.
// Edge weights are kilometres; 0 means "no direct road".
// ============================================================
#ifndef DELIVERY_GRAPH_H
#define DELIVERY_GRAPH_H

#include <iostream>
#include <string>
#include <vector>

class DeliveryGraph {
public:
    static const int N = 6;
    static const int INF = 999999;

    static const std::string& location(int i) {
        static const std::string locs[N] = {
            "University Canteen", "Bakery", "Restaurant",
            "Community Center", "Food Bank", "Shelter"
        };
        return locs[i];
    }

    // Road distances in km (symmetric). 0 = no direct road.
    static int road(int i, int j) {
        static const int g[N][N] = {
            {0, 4, 2, 0, 0, 0},
            {4, 0, 1, 5, 0, 0},
            {2, 1, 0, 8, 10, 0},
            {0, 5, 8, 0, 2, 6},
            {0, 0, 10, 2, 0, 3},
            {0, 0, 0, 6, 3, 0}
        };
        return g[i][j];
    }

    static void showLocations() {
        std::cout << "\n===== AVAILABLE LOCATIONS =====\n";
        for (int i = 0; i < N; i++)
            std::cout << "  " << i + 1 << ". " << location(i) << "\n";
    }

    // Dijkstra from source to destination (0-based).
    // Returns the route as a list of place indices and sets
    // totalKm; returns false when no route exists.
    static bool shortestRoute(int source, int destination,
                              std::vector<int>& route, int& totalKm) {
        int distance[N];
        int parent[N];
        bool visited[N];
        for (int i = 0; i < N; i++) {
            distance[i] = INF;
            parent[i] = -1;
            visited[i] = false;
        }
        distance[source] = 0;

        for (int i = 0; i < N - 1; i++) {
            int minimum = INF, u = -1;
            for (int j = 0; j < N; j++)
                if (!visited[j] && distance[j] < minimum) {
                    minimum = distance[j];
                    u = j;
                }
            if (u == -1) break;
            visited[u] = true;
            for (int v = 0; v < N; v++) {
                if (road(u, v) > 0 && !visited[v] &&
                    distance[u] + road(u, v) < distance[v]) {
                    distance[v] = distance[u] + road(u, v);
                    parent[v] = u;
                }
            }
        }

        if (distance[destination] == INF) return false;
        totalKm = distance[destination];
        route.clear();
        for (int cur = destination; cur != -1; cur = parent[cur])
            route.push_back(cur);
        return true;
    }

    static void printRoute(const std::vector<int>& route, int totalKm) {
        std::cout << "\n===== SHORTEST DELIVERY ROUTE =====\n  ";
        for (int i = (int)route.size() - 1; i >= 0; i--) {
            std::cout << location(route[i]);
            if (i > 0) std::cout << " -> ";
        }
        std::cout << "\n  Total Distance: " << totalKm << " km\n";
    }
};

#endif
