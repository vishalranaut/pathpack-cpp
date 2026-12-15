#pragma once
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>
namespace transit {
using Cost = long long;
using Point = std::pair<int, Cost>;
struct Ride {
  int from, to, depart, arrive, delay;
};
struct Walk {
  int from, to, minutes;
};
inline std::vector<Point> route(int n, int start, int end, int time, int rounds,
                                const std::vector<Ride> &rides,
                                const std::vector<Walk> &walks) {
  auto valid = [&](int a) { return a >= 0 && a < n; };
  if (!valid(start) || !valid(end) || time < 0 || rounds < 0 || rounds > 1000)
    throw std::invalid_argument("bounds");
  using Item = std::pair<Cost, int>;
  std::vector<std::vector<Item>> edges(n);
  for (auto w : walks) {
    if (!valid(w.from) || !valid(w.to) || w.minutes < 0)
      throw std::invalid_argument("walk");
    edges[w.from].push_back({w.minutes, w.to});
  }
  for (auto r : rides)
    if (!valid(r.from) || !valid(r.to) || r.depart < 0 || r.arrive < r.depart ||
        r.delay < 0)
      throw std::invalid_argument("ride");
  constexpr Cost inf = std::numeric_limits<Cost>::max();
  std::vector<Cost> d(n, inf);
  std::vector<char> marked(n, 0);
  d[start] = time;
  marked[start] = 1;
  std::vector<Point> pareto;
  for (int k = 0; k <= rounds; k++) {
    if (k) {
      auto old = d;
      for (auto r : rides) {
        Cost arr = Cost(r.arrive) + r.delay;
        if (old[r.from] <= Cost(r.depart) + r.delay && arr < d[r.to]) {
          d[r.to] = arr;
          marked[r.to] = 1;
        }
      }
    }
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    for (int i = 0; i < n; i++)
      if (marked[i]) {
        q.emplace(d[i], i);
        marked[i] = 0;
      }
    while (!q.empty()) {
      auto [t, u] = q.top();
      q.pop();
      if (t != d[u])
        continue;
      for (auto [w, v] : edges[u])
        if (w < inf - t && t + w < d[v]) {
          d[v] = t + w;
          q.emplace(d[v], v);
        }
    }
    if (d[end] < inf && (pareto.empty() || pareto.back().second > d[end]))
      pareto.emplace_back(k, d[end]);
  }
  return pareto;
}
} // namespace transit
