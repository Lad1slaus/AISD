#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

struct Route {
    vector<int> cities;
    long long length = 0;
};

template <typename T>
bool readValue(const char* prompt, T& value, T minimum) {
    string line;
    while (cout << prompt && getline(cin, line)) {
        istringstream input(line);
        char extra;
        if (input >> value && !(input >> extra) && isfinite(value) && value >= minimum)
            return true;
        cout << "Некорректное значение. Повторите ввод.\n";
    }
    return false;
}

Route buildRoute(int start, const vector<vector<int>>& distances,
                 const vector<vector<double>>& pheromones,
                 double alpha, double beta, mt19937& generator) {
    const int n = static_cast<int>(distances.size());
    const double scale = max({1.0, alpha, beta});
    const double pheromoneWeight = alpha / scale;
    const double distanceWeight = beta / scale;
    vector<bool> visited(n, false);
    vector<int> candidates;
    vector<double> weights;
    Route route;
    int current = start;

    route.cities.push_back(start);
    visited[start] = true;

    while (route.cities.size() < distances.size()) {
        candidates.clear();
        weights.clear();
        for (int city = 0; city < n; ++city) {
            if (!visited[city]) {
                candidates.push_back(city);
                weights.push_back(pheromoneWeight * log(pheromones[current][city])
                                  - distanceWeight * log(distances[current][city]));
            }
        }

        // Логарифмы позволяют вычислить вероятности без переполнения степеней.
        const double maxWeight = *max_element(weights.begin(), weights.end());
        for (double& weight : weights)
            weight = exp((weight - maxWeight) * scale);

        discrete_distribution<int> choose(weights.begin(), weights.end());
        const int next = candidates[choose(generator)];
        route.length += distances[current][next];
        route.cities.push_back(next);
        visited[next] = true;
        current = next;
    }

    route.length += distances[current][start];
    route.cities.push_back(start);
    return route;
}

void antColony(const vector<vector<int>>& distances, double initialPheromone,
                double alpha, double beta, int iterations, mt19937& generator) {
    const int n = static_cast<int>(distances.size());
    const double evaporation = 0.5;
    const double minPheromone = numeric_limits<double>::min();
    vector<vector<double>> pheromones(n, vector<double>(n, initialPheromone));
    vector<Route> routes(n);
    Route best;

    for (int iteration = 0; iteration < iterations; ++iteration) {
        for (int start = 0; start < n; ++start) {
            routes[start] = buildRoute(start, distances, pheromones, alpha, beta, generator);
            if (best.cities.empty() || routes[start].length < best.length)
                best = routes[start];
        }

        // Сначала испарение, затем вклад каждого муравья в пройденные рёбра.
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                pheromones[i][j] = max(minPheromone, pheromones[i][j] * (1.0 - evaporation));
                pheromones[j][i] = pheromones[i][j];
            }
        }

        for (const Route& route : routes) {
            if (route.length == 0)
                continue;
            const double deposit = 1.0 / route.length;
            for (size_t edge = 1; edge < route.cities.size(); ++edge) {
                const int from = route.cities[edge - 1];
                const int to = route.cities[edge];
                pheromones[from][to] += deposit;
                pheromones[to][from] = pheromones[from][to];
            }
        }

        cout << "\nИтерация " << iteration + 1 << '\n';
        cout << "Лучший маршрут: " << best.cities.front() + 1;
        for (size_t i = 1; i < best.cities.size(); ++i)
            cout << " -> " << best.cities[i] + 1;
        cout << "\nДлина маршрута: " << best.length << '\n';
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n, iterations;
    double initialPheromone, alpha, beta;
    if (!readValue("Количество городов (от 1): ", n, 1)
        || !readValue("Начальный уровень феромона (> 0): ", initialPheromone,
                      numeric_limits<double>::denorm_min())
        || !readValue("Альфа (>= 0): ", alpha, 0.0)
        || !readValue("Бета (>= 0): ", beta, 0.0)
        || !readValue("Количество итераций (от 1): ", iterations, 1)) {
        return 0;
    }

    mt19937 generator(random_device{}());
    uniform_int_distribution<int> randomDistance(1, 100);
    vector<vector<int>> distances(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            distances[i][j] = randomDistance(generator);
            distances[j][i] = distances[i][j];
        }
    }

    cout << "\nМатрица расстояний:\n";
    for (const vector<int>& row : distances) {
        for (int distance : row)
            cout << setw(5) << distance;
        cout << '\n';
    }

    antColony(distances, initialPheromone, alpha, beta, iterations, generator);
    return 0;
}
