#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#ifndef ONLINE_JUDGE
    #include "debug.h"
    #define LOCAL
#else
    #define dbg(...)
#endif
using namespace __gnu_pbds;
using namespace std;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<uint64_t> dist(1, UINT64_MAX);
//dist(rng);
#define  ll  long long
#define int long long
// ll modu=1e9+7;
ll modu=998244353;
// ll modu=1e6 +3;
ll inf=1e18+69;
const ll maxxx=5e5+ 69;
// using t=pair<int,int>;
// vector<int >adj[maxxx];
// typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;
// int fact[maxxx],invfact[maxxx];
// vector<int>spf(maxxx);
// vector<int>lpf(maxxx);
// vector<int>factors[maxxx];
//int dp[maxxx][maxxx];
// int h[maxxx];
int rec(int n , int idx, int last , int sum, int m) {
    if (idx==n) return (sum==m);
    int rest=(n-idx-1);
    if (rest*(last-1)+sum<m) return 0;
    if (rest+)
}
void solve() {
    int n ;
    cin>>n;
int m ;
    cin>>m;
    cout<<rec(n,0,m+2,0,m);
}
int32_t main() {
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    freopen("error.txt", "w", stderr);
    // std::cout << "Data to filef \n" << std::flush;

#endif
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t=1;
    // precompute();
    // doo1();
    // doo2();
    cin>>t ;
    while(t--)  solve();
}