#include "setup.h"
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<uint64_t> dist(1, UINT64_MAX);
//dist(rng);
#define  ll  long long
#define int long long
ll modu=1e9+7;
//ll modu=998244353;
ll inf=1e18+69;
const ll maxxx=5e5+ 69;
//int val[maxxx];
//using t=pair<int,int>;
vector<int>adj[maxxx];
// vector<int>adj2[maxxx];
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;
//vector<int>maxi(maxxx);
//vector<int>adj2[maxxx];
//map<int,int>mpp[maxxx];
//vector<int>val(maxxx);
//int fact[maxxx],invfact[maxxx];
//int dp[maxxx][maxxx];
/*


*/
vector<int> fact(maxxx), invfact(maxxx);
ll ex(ll a , ll b, ll modu) {ll ans=1;
    while(b) {if(b&1){ans= (ans*a)%modu;b--;}
        a=(a*a)%modu;
        b/=2;}
    return ans ;}

ll invmodu( ll a , ll modu) {return ex(a,modu-2,modu);}
void precompute() {
    fact[0] = invfact[0] = 1;
    for(int i = 1; i < maxxx; i++) {
        fact[i] = fact[i-1] * i % modu;

    }
    invfact[maxxx-1]=invmodu(fact[maxxx-1],modu);
    for(int i=maxxx-2;i>=0;i--) {
        invfact[i]=(invfact[i+1]*(i+1))%modu;
    }
}
int ncr(int n, int r) {
    if(r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % modu * invfact[n - r] % modu;
}
vector<int>spf(maxxx), factors[maxxx];
void doo(){
    for(int i = 2;i<=maxxx;i++)spf[i]=i;
    for(int i=4;i<=maxxx;i+= 2)spf[i]=2;
    for(int i =3;i*i<=maxxx;i++) {
        if (spf[i]==i) {
            for (int j=i*i;j<=maxxx;j += i) {
                if (spf[j]==j)
                    spf[j]=i;
            }
        }
    }
    for( int i=2;i<maxxx;i++) {
        int t=i;
        while(t>1) {
            factors[i].push_back(spf[t]);
            int temp=spf[t];
            while(t%temp==0)t/=temp;
        }
    }


}
vector<int>prime;
vector<bool> balle(maxxx,true);
// void doo(){
//
//  for( int i=2;i*i<maxxx;i++) for( int j=i*i;j<maxxx;j+=i) balle[j]=0;
//  for( int i=2;i<maxxx;i++) if(balle[i])prime.push_back(i);
// balle[1]=0;
// }

// struct segment{
//     int n;
//     vector<int> tree;
//     // segmentst(n);
//     // st.build(arr, 1, 0, n - 1);
//     segment(int n) {
//         this->n = n;
//         tree.resize(4 * n);
//     }
//     // merge ko change karna hei
//     // query wala pe defualt value change karna hei
//     int merge(int a, int b) {return (a+b);}
//
//     void build(vector<int>& arr,int node,int start,int end) {
//         if (start==end) {
//             tree[node] = arr[start];
//         } else {
//             int mid=(start+end)>>1;
//             build(arr,2 * node,start,mid);
//             build(arr,2 * node + 1,mid + 1,end);
//             tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
//         }
//     }
//
//     void update(int node, int start, int end, int idx, int val) {
//         if (start==end) {
//             tree[node]=val;
//         } else {
//             int mid=(start + end)>>1;
//             if(idx<=mid)
//                 update(2 * node,start, mid,idx,val);
//             else
//                 update(2 * node + 1, mid + 1, end,idx,val);
//             tree[node]=merge(tree[2 * node], tree[2 * node + 1]);
//         }
//     }
//
//     int query(int node, int start, int end, int l, int r) {
//         if (r < start || end < l) return 0;   // defualt value ko return kar
//         if (l <= start && end <= r) return tree[node];
//         int mid = (start + end) / 2;
//         int q1 = query(2 * node, start, mid, l, r);
//         int q2 = query(2 * node + 1, mid + 1, end, l, r);
//         return merge(q1, q2);
//     }
//     int rangequery(int l , int r) {
//         return query(1,0,n-1,l,r);
//     }
//     void update(int pos, int val) {
//         update(1,0,n-1,pos,val);
//     }
//
// };

struct node {
    long long ans;
    long long left;
    long long right;


    node(long long v) {
        ans = 0;
        left = v;
        right = v;
    }

    node() {
        ans = 0;
        left = 1e18;
        right = -1e18;
    }
};

struct node2 {
    long long ans;
    long long left;
    long long right;


    node2(long long v) {
        ans = 0;
        left = v;
        right = v;
    }


    node2() {
        ans = 0;
        left = -1e18;
        right = 1e18;
    }
};

struct NodeSum {
    long long val;
    int idx;

    NodeSum(long long v, int i) {
        val = v;
        idx = i;
    }

    NodeSum() {
        val = 0;
        idx = -1;
    }
};

template <typename T>
struct segment_tree {
    int n;
    vector<T> tree;

    T def;
    function<T(const T&, const T&)> merge;

    segment_tree(int n, T _def,
                 function<T(const T&, const T&)> _merge) {

        this->n = n;
        def = _def;
        merge = _merge;

        tree.assign(4 * n, def);
    }

    void build(vector<T>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) >> 1;
          build(arr, 2 * node, start, mid);
          build(arr, 2 * node + 1, mid + 1, end);
            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
    }

    void update(int node, int start, int end, int idx, T val) {
        if (start == end) {
            tree[node] = val;
            return;
        }

        int mid = (start + end) >> 1;
        if (idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);

        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    T query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return def;

        if (l <= start && end <= r) return tree[node];

        int mid = (start + end) >> 1;
        T q1 = query(2 * node, start, mid, l, r);
        T q2 = query(2 * node + 1, mid + 1, end, l, r);

        return merge(q1, q2);
    }

    void point_update(int idx, T val) {
        update(1, 0, n - 1, idx, val);
    }

    T range_query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
//    auto merge = [](NodeSum a, NodeSum b) {
//        return NodeSum(a.val + b.val, -1);
//    };
//
//    segment_tree<NodeSum> st(n, NodeSum(), merge);
//
//    st.build(arr, 1, 0, n - 1);
//
//// update index i
//    st.point_update(i, NodeSum(new_val, i));
//
//// query range
//    auto res = st.range_query(l, r);
};

auto mergemini(NodeSum a , NodeSum b) {
    NodeSum ans;
    ans.val = min(a.val, b.val);
    return ans;
}
auto mergemaxi(NodeSum a , NodeSum b) {
    NodeSum ans;
    ans.val = max(a.val, b.val);
    return ans;
}


void store(int&  d, segment_tree<NodeSum>&mintree,segment_tree<NodeSum>&maxtree,int& len , int s,vector<int>&minis,vector<int>&maxis,vector<int>&have) {
if(d!=len) return ;
    int  maxi=maxtree.range_query(s,s+len-1).val;
    int mini=mintree.range_query(s,s+len-1).val;
    if(maxi-mini!=len-1) return ;
    int l=mini;
    int h=maxi;
    if(maxis[l]==-1) {
        maxis[l]=s;
        minis[l]=s;
        have.push_back(l);
    }else {
        minis[l]=min(minis[l],s);
        maxis[l]=max(maxis[l],s);
    }


}
vector<int>cnt(maxxx);
void solve() {
    int n ;
    cin>>n;
    vector<int>v(n);
    for(int i=0;i<n;i++) cin>>v[i];
// ek toh same length;
     // dusra non over lapping
     // binary search karu ?
     // a,b,c,d  k lengh pphir muje b c d ke leke karna pdega
     // nsquare huh
     // more like sliding window
     // nah bc reaarnage kar sakte
     // .max and mini ke beech L hona chahiye aur distinct hona chahiye
     //
    vector<NodeSum>arr(n);
    for (int i=0;i<n;i++) arr[i] = NodeSum(v[i], i);
    segment_tree<NodeSum> mintree(n, NodeSum(inf, -1),  mergemini);
    segment_tree<NodeSum> maxtree(n, NodeSum(-inf, -1), mergemaxi);
    mintree.build(arr, 1, 0, n - 1);
    maxtree.build(arr, 1, 0, n - 1);
    // auto merge = [](NodeSum a, NodeSum b) {
    //         return NodeSum(a.val + b.val, -1);
    //     };
    //
    //     segment_tree<NodeSum> st(n, NodeSum(), merge);
    //
    //     st.build(arr, 1, 0, n - 1);
    //
    // // update index i
    //     st/.point_update(i, NodeSum(new_val, i));
    //
    // // query range
    //     a/uto res = st.range_query(l, r);
vector<int>minis(n+2,1e9), maxis(n+2,-1);
    int ans=0;
int low=(n/2)-sqrt(n/2);
    for(int i=(n)/2;i>=low;i--) {
        int d=0;
        for(int j=0;j<=n;j++) cnt[j]=0;
for(int j=0;j<i;j++) {
    d+=!cnt[v[j]];
    cnt[v[j]]++;
}
        vector<int>have;
        store(d,mintree,maxtree,i,0,minis,maxis,have);
        for(int s=1;s+i<=n;s++) {
            int bye=v[s-1];
            cnt[bye]--;
            if(cnt[bye]==0)  d--;
            int hi=v[s+i-1];
            d+=!cnt[hi]; cnt[hi]++;
store(d,mintree,maxtree,i,s,minis,maxis,have);

        }
        for(int j=0;j<have.size();j++) {
            int l=have[j];
            int need=l+i;
            if(need<=n&&maxis[need]!=-1) {
                int found=max(maxis[need]-minis[l],maxis[l]-minis[need]);
            if(found>=i) {
                ans=i;
                break;
            }
            }
        }
        for(auto x:have) {maxis[x]=-1;
            minis[x]=1e9;

        }
if(ans!=0) break;
    }
 if(ans){   cout<<ans<<"\n"; return ;}
int start=sqrt(n/2);
    for(int i=0;i<=min(start,low);i++) {
        int d=0;
        for(int j=0;j<=n;j++) cnt[j]=0;
        for(int j=0;j<i;j++) {
            d+=!cnt[v[j]];
            cnt[v[j]]++;
        }
        vector<int>have;
        store(d,mintree,maxtree,i,0,minis,maxis,have);
        for(int s=1;s+i<=n;s++) {
            int bye=v[s-1];
            cnt[bye]--;
            if(cnt[bye]==0)  d--;
            int hi=v[s+i-1];
            d+=!cnt[hi]; cnt[hi]++;
            store(d,mintree,maxtree,i,s,minis,maxis,have);

        }
        for(int j=0;j<have.size();j++) {
            int l=have[j];
            int need=l+i;
            if(need<=n&&maxis[need]!=-1) {
                int found=max(maxis[need]-minis[l],maxis[l]-minis[need]);
                if(found>=i) {
                    ans=i;
                    break;
                }
            }
        }
        for(auto x:have) {maxis[x]=-1;
            minis[x]=1e9;

        }

    }
    if(ans){   cout<<ans<<"\n"; return ;}

    for(int i=low-1;i>=(min(low+1,start+1));i--) {
        int d=0;
        for(int j=0;j<=n;j++) cnt[j]=0;
        for(int j=0;j<i;j++) {
            d+=!cnt[v[j]];
            cnt[v[j]]++;
        }
        vector<int>have;
        store(d,mintree,maxtree,i,0,minis,maxis,have);
        for(int s=1;s+i<=n;s++) {
            int bye=v[s-1];
            cnt[bye]--;
            if(cnt[bye]==0)  d--;
            int hi=v[s+i-1];
            d+=!cnt[hi]; cnt[hi]++;
            store(d,mintree,maxtree,i,s,minis,maxis,have);

        }
        for(int j=0;j<have.size();j++) {
            int l=have[j];
            int need=l+i;
            if(need<=n&&maxis[need]!=-1) {
                int found=max(maxis[need]-minis[l],maxis[l]-minis[need]);
                if(found>=i) {
                    ans=i;
                    break;
                }
            }
        }
        for(auto x:have) {maxis[x]=-1;
            minis[x]=1e9;

        }
        if(ans!=0) break;
    }
    if(ans){   cout<<ans<<"\n"; return ;}



}


int32_t main() {
    setup();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t=1;
    // doo();
    // precompute();
    cin>>t ;
    while(t--)  solve();
}