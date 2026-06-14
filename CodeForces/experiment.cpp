#include "setup.h"
#include <bits/stdc++.h>
#define  ll  long long
using namespace std;
void solve() {
    ll  n,maxi=0; cin>>n;
    // map<ll,ll>dp;
    vector<ll>v(n+1),dp(n+1,1);
    for(int i=1;i<=n;i++) cin>>v[i];
    if(n==1) {cout<<1<<endl; return ;}
    vector<vector<ll>>div(n+1);
    for(int i=1;i<=n;i++) {
        for(int j=2*i;j<=n;j+=i)
            div[j].push_back(i);}
    for(int i=2;i<=n;i++) {

        for(int j=0;j<div[i].size();j++) {
            if(v[div[i][j]]<v[i]) {
                dp[i]=max(dp[i],dp[div[i][j]]+1);

            }

        }
        maxi=max(dp[i],maxi);
    }
    cout<<maxi<<"\n";
}
int main() {
     setup();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    cin>>t;

    while(t--)  solve();
}
