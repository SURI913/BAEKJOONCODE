#define MAX 101

#include<iostream>
#include<vector>

int parent[MAX];
int depth[MAX];
int result[MAX];

void init(int n) {
	for (int i = 1; i <= n; i++) {
		parent[i] = i;
		depth[i] = 0;
		result[i] = 1;
	}
}

int Find(int x) {
	if (parent[x] == x) return x;

	parent[x] = Find(parent[x]);
	return parent[x];
}

void Union(int x, int y) {
	int rootX = Find(x);
	int rootY = Find(y);

	if (rootX != rootY) {
		if (depth[rootX] < depth[rootY]) {
			parent[rootX] = rootY;
			result[rootY] += result[rootX];
		}
		else if (depth[rootX] > depth[rootY]) {
			parent[rootY] = rootX;
			result[rootX] += result[rootY];
		}
		else {
			// 높이가 같으면 rootX를 대표로 선택
			parent[rootY] = rootX;
			depth[rootX] = depth[rootY] + 1;
			result[rootX] += result[rootY];
		}
		
	}
}

int main() {
	// 유니온 파인드 문제

	int v,u; //정점, 간선
	std::cin >> v >> u;
	init(v);
	for (int i = 0; i < u; i++) {
		int a, b;
		std::cin >> a >> b;
		Union(a, b);
	}
	//자기자신 제외
	std::cout << result[Find(1)]-1 << std::endl;

	return 0;
}

