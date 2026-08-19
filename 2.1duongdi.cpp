#include <bits/stdc++.h>
using namespace std;

int n, u, v, a[105][105], parent[105];
bool visited[105], found = false;

void dfs(int x) {
    visited[x] = true;                                  // đánh dấu đã thăm x
    if (x == v) { found = true; return; }               // nếu tới v thì dừng

    for (int i = 1; i <= n; i++)
        if (a[x][i] == 1 && visited[i] == false) {      // có cạnh x→i và i chưa thăm
            parent[i] = x;                              // lưu i đi từ x
            dfs(i);                                     // DFS tiếp từ i
            if (found == true) return;                  // nếu đã tìm thấy v thì dừng luôn
        }
}

int main() {
    freopen("TK.INP", "r", stdin);
    freopen("TK.OUT", "w", stdout);

    int t; cin >> t >> n >> u >> v;                     // nhập loại bài, số đỉnh, u, v

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];                             // nhập ma trận kề

    if (t == 1) {
        int cnt = 0;
        for (int k = 1; k <= n; k++)
            if (a[u][k] == 1 && a[k][v] == 1) cnt++;    // tồn tại u→k và k→v ⇒ 1 đường đi dài 2
        cout << cnt;
    }
    else {
        for (int i = 1; i <= n; i++) {
            visited[i] = false;                         // reset chưa thăm
            parent[i] = -1;                             // chưa có cha
        }

        dfs(u);                                         // bắt đầu DFS từ u

        if (found == false) cout << 0;                  // không có đường đi
        else {
            vector<int> path;
            for (int cur = v; cur != -1; cur = parent[cur])
                path.push_back(cur);                    // lần ngược từ v về u

            reverse(path.begin(), path.end());          // đảo lại thành u → v

            for (int x : path) cout << x << " ";        // in đường đi
        }
    }

    return 0;
}