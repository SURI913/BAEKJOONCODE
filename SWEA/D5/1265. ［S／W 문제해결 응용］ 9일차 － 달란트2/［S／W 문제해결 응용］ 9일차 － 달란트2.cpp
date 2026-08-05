#include <iostream>
using namespace std;

int N, P;
long long result;

int main()
{
	int T;
	cin >> T;
	for (int test_case = 1; test_case <= T; test_case++) {
		cin >> N >> P; // 달란트, 묶음

		int cnt = N / P;
		int r = N % P;
		result = 1;
		for (int i = 0; i < P; i++) {
			int num = cnt;
			if (r > 0) {
				num++;
				r--;
			}
			result *= num;
		}

		cout << '#' << test_case << ' ' << result << endl;
	}
}