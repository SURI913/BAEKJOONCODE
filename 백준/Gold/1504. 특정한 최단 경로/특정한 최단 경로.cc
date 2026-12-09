#define MAX 801
#define INF 987654321

#include <iostream>
#include <queue>
#include <utility>
#include <algorithm>

int N, E, v1, v2;
std::vector<std::pair<int,int>> graph[MAX];

std::vector<int> dijkstra(int start, int cost) {
	std::priority_queue<
		std::pair<int, int>,
		std::vector<std::pair<int,int>>,
		std::greater<std::pair<int, int>>
	> pq;

	std::vector<int> dist(N + 1, INF);

	dist[start] = cost;
	pq.push({ cost, start });

	while (!pq.empty()) {
		int cCost = pq.top().first;
		int current = pq.top().second;
		pq.pop();

		/// 이전에 넣은 낡은 후보 검사
		if (cCost > dist[current]) continue;

		for (auto edge : graph[current]) {
			int nCost = edge.first;
			int nNode = edge.second;

			int candidate = cCost + nCost;
			if (candidate < dist[nNode]) {
				pq.push({ candidate, nNode });
				dist[nNode] = candidate;
			}
		}
	}

	return dist;
}

int main() {

	std::cin >> N >> E;
	
	for (int i = 0; i < E; i++) {
		int a, b, cost;
		std::cin >> a >> b >> cost;
		graph[a].push_back({ cost,b });
		graph[b].push_back({ cost,a });
	}

	std::cin >> v1 >> v2;

	std::vector<int> from1 = dijkstra(1, 0);
	std::vector<int> fromV1 = dijkstra(v1, 0);
	std::vector<int> fromV2 = dijkstra(v2, 0);

	int result;
	// 1 -> v1 -> v2 -> N  vs  1 -> v2 -> v1 -> N
	if (from1[v1] == INF || fromV1[v2] == INF || fromV2[N] == INF ||
		from1[v2] == INF || fromV2[v1] == INF || fromV1[N] == INF) {
		result = -1;
	}
	else {
		result = std::min(
			from1[v1] + fromV1[v2] + fromV2[N],
			from1[v2] + fromV2[v1] + fromV1[N]
		);
	}
	
	std::cout << result << std::endl;

	return 0;
}