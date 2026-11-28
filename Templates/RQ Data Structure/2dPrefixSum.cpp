const int MAXN = 1005;
int n, m;
long long s[MAXN][MAXN];   // 1-indexed, row/col 0 stay 0

void build() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            s[i][j] += s[i-1][j] + s[i][j-1] - s[i-1][j-1];
}

// sum of rectangle with corners (r1,c1) top-left and (r2,c2) bottom-right
long long query(int r1, int c1, int r2, int c2) {
    return s[r2][c2] - s[r1-1][c2] - s[r2][c1-1] + s[r1-1][c1-1];
}

// usage:
// cin >> n >> m;
// for i in 1..n, j in 1..m: cin >> s[i][j];
// build();
// query(r1, c1, r2, c2);
