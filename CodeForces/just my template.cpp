//
// Created by Yash
// 25-01-2025.
//
#include "setup.h"
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
#define  ll  long long
#define int long long
#define ld long double
// struct cmp {
//  bool operator()(auto p1, auto p2 ) {
//   if(p1.first<p2.first) return true;
//   else if( p1.first==p2.first) return (p1.second<p2.second);
//   return false;
//  }
// };
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> pbds;
typedef tree<pair<int,int>,null_type, less<pair<int,int>>,  rb_tree_tag, tree_order_statistics_node_update> pbds2;
// //
ll modu=1e9+7;
// ll modu=998244353;
ll inf=1e18+69;
const ll maxxx=2*1e5+69;

// public:
// const ll maxxx=2*1e5+69;
vector<int> fact(maxxx), invfact(maxxx);
ll ex(ll a , ll b, ll modu) {ll ans=1;
    while(b) {if(b&1){ans= (ans*a)%modu;b--;}
        a=(a*a)%modu;
        b/=2;}
    return ans ;}

ll invmodu( ll a , ll modu) {return ex(a,modu-2,modu);}

****************************************************************
bool dfs(int node, int parent , int& black , int &red){
    if(color[node]==0) black++;
    else red++;
    int ok=1;
    for(auto child:adj[node]){
        if(child==parent) continue;
        if(color[child]==-1)

        { color[child]=1^color[node];
            ok&=dfs(child,node,black, red);
        }
        else if(color[child]==color[node]) ok=0;
    }

    return ok;
}

*****************************************************************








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


class DSU {

public:
    vector<int> parent;
    vector<int> size;
    vector<int>Minimum;
    DSU(int n ) {
        parent.resize(n);
        size.resize(n);
        for(int i=0;i<n;i++) size[i]=1;
        for(int i=0;i<n;i++) parent[i]=i;
        Minimum.assign(n,1e9);
    }
    int Up(int node) {
        if(node==parent[node]) return node;
        return parent[node]=Up(parent[node]);
    }
    void Union(int a , int b ,int w ) {
        int Upa=Up(a);
        int Upb=Up(b);
        int sa=size[Upa];
        int sb=size[Upb];
        if(Upa==Upb) return ;
        int mini=min(Minimum[Upa],Minimum[Upb]);
        mini=min(mini,w);
        if(sa>sb) {
            size[Upa]+=size[Upb];
            parent[Upb]=Upa;
            Minimum[Upa]=mini;
        }else {
            size[Upb]+=size[Upa];
            parent[Upa]=Upb;
            Minimum[Upb]=mini;
        }
    }

    int small(int node) {
        return Minimum[Up(node)];

    }





};



vector<int>prime;
vector<bool> balle(1000007,true);
void doo(){

 for( int i=2;i*i<=1000007;i++) for( int j=i*i;j<=1000007;j+=i) balle[j]=0;
 for( int i=2;i<1000007;i++) if(balle[i])prime.push_back(i);
balle[1]=0;
}
//map<int,int>mpp;
vector<int> phi(maxxx + 1);
void do_phi(int n) {

    phi[0] = 0;
    phi[1] = 1;
    for (int i = 2; i <= n; i++)
        phi[i] = i - 1;

    for (int i = 2; i <= n; i++)
        for (int j = 2 * i; j <= n; j += i)
            phi[j] -= phi[i];
}
vector<ll> subarrayMaxSums(const vector<ll>& a) {
    int m = a.size();
    vector<ll> res(m);
    vector<pair<ll,ll>> st;          // {value, count}
    ll cur = 0;
    for (int i = 0; i < m; i++) {
        ll cnt = 1;
        while (!st.empty() && st.back().first <= a[i]) {
            cur -= st.back().first * st.back().second;
            cnt += st.back().second;
            st.pop_back();
        }
        cur += a[i] * cnt;
        st.push_back({a[i], cnt});
        res[i] = cur;
    }
    return res;
}
int do_ind_phi(int n) {
    int result = n;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            while (n % i == 0)
                n /= i;
          result -= result / i;
        }
    }
    if (n > 1)
        result -= result / n;
    return result;
}
// vector<int>factors[maxxx];
 // vector<ll>multiples[maxxx];
 // void doo() {
 //     for( int i=2;i<=1e5+69;i++) {
 //         for( int j=i;j<=1e5+69;j+=i) {
 //             multiples[i].push_back(j);
 //             factors[j].push_back(i);
 //         }
 //     }
 //
 //
 // }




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




struct segment{
     int n;
     vector<int> tree;
     // segmentst(n);
     // st.build(arr, 1, 0, n - 1);
     segment(int n) {
         this->n = n;
         tree.resize(4 * n);
     }
     // merge ko change karna hei
     // query wala pe defualt value change karna hei
     int merge(int a, int b) {return (a+b);}

    void build(vector<int>& arr,int node,int start,int end) {
         if (start==end) {
             tree[node] = arr[start];
         } else {
             int mid=(start+end)>>1;
             build(arr,2 * node,start,mid);
             build(arr,2 * node + 1,mid + 1,end);
             tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
         }
     }

     void update(int node, int start, int end, int idx, int val) {
         if (start==end) {
             tree[node]=val;
         } else {
             int mid=(start + end)>>1;
             if(idx<=mid)
                 update(2 * node,start, mid,idx,val);
             else
                 update(2 * node + 1, mid + 1, end,idx,val);
             tree[node]=merge(tree[2 * node], tree[2 * node + 1]);
         }
     }

     int query(int node, int start, int end, int l, int r) {
         if (r < start || end < l) return 0;   // defualt value ko return kar
         if (l <= start && end <= r) return tree[node];
         int mid = (start + end) / 2;
         int q1 = query(2 * node, start, mid, l, r);
         int q2 = query(2 * node + 1, mid + 1, end, l, r);
         return merge(q1, q2);
     }
    int rangequery(int l , int r) {
         return query(1,0,n-1,l,r);
     }
    void update(int pos, int val) {
         update(1,0,n-1,pos,val);
     }

 };



 // ** LAZY******************************************


struct lsegment {
    int n;
    vector<ll> tree, lazy;
    // st.build(arr, 1, 0, n - 1);
    lsegment(int size) {
        n = size;
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    ll merge(ll a, ll b) {
        return (a+b);
    }


    void push(int node, int start, int end) {
        if (lazy[node] != 0) {
            tree[node] += (end - start + 1) * lazy[node];
            if (start != end) {
                lazy[2*node] += lazy[node];
                lazy[2*node+1] += lazy[node];
            }
            lazy[node] = 0;
        }
    }

    void build(vector<ll>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(arr, 2*node, start, mid);
            build(arr, 2*node+1, mid+1, end);
            tree[node] = merge(tree[2*node], tree[2*node+1]);
        }
    }
    void update(int node, int start, int end, int l, int r, ll val) {
        push(node, start, end);
        if (r < start || end < l) return;
        if (l <= start && end <= r) {
            lazy[node] += val;
            push(node, start, end);
            return;
        }
        int mid = (start+end)>>1;
        update(2*node,start, mid, l, r, val);
        update(2*node+1, mid+1, end, l, r, val);
        tree[node] = merge(tree[2*node], tree[2*node+1]);
    }
    ll query(int node, int start, int end, int l, int r) {
        push(node,start,end);
        if (r<start||end <l) return 0ll; // isko change karo
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end)>>1;
        ll q1 = query(2*node, start, mid, l, r);
        ll q2 = query(2*node+1, mid+1, end, l, r);
        return merge(q1, q2);
    }
};

//************* ultimate****************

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

template <typename T>
struct segment {
    int n;
    vector<T> tree;
    T def;
    function<T(const T&, const T&)> merge;

    segment(int n, T _def, function<T(const T&, const T&)> _merge) {
        this->n = n;
        def = _def;
        merge = _merge;
        tree.resize(4 * n, def);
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
        } else {
            int mid = (start + end) >> 1;
            if (idx <= mid)
                update(2 * node, start, mid, idx, val);
            else
                update(2 * node + 1, mid + 1, end, idx, val);

            tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
        }
    }

    T query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return def;
        if (l <= start && end <= r) return tree[node];

        int mid = (start + end) >> 1;
        T q1 = query(2 * node, start, mid, l, r);
        T q2 = query(2 * node + 1, mid + 1, end, l, r);

        return merge(q1, q2);
    }

    T rangequery(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }

    void update(int pos, T val) {
        update(1, 0, n - 1, pos, val);
    }
};
**************************************************************


struct NodeSum {
    long long val;

    NodeSum(long long v) {
        val = v;
    }

    NodeSum() {
        val = 0;
    }
};
template <typename T, typename U>
struct lazy_segment {
    int n;
    vector<T> tree;
    vector<U> lazy;

    T def;
    U lazy_def;

    function<T(const T&, const T&)> merge;
    function<void(T&, U, int, int)> apply;
    function<void(U&, U)> compose;

    lazy_segment(int n, T _def, U _lazy_def,
                 function<T(const T&, const T&)> _merge,
                 function<void(T&, U, int, int)> _apply,
                 function<void(U&, U)> _compose) {

        this->n = n;
        def = _def;
        lazy_def = _lazy_def;
        merge = _merge;
        apply = _apply;
        compose = _compose;

        tree.assign(4 * n, def);
        lazy.assign(4 * n, lazy_def);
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

    void push(int node, int start, int end) {
        if (lazy[node] != lazy_def) {
            apply(tree[node], lazy[node], start, end);

            if (start != end) {
                compose(lazy[2 * node], lazy[node]);
                compose(lazy[2 * node + 1], lazy[node]);
            }

            lazy[node] = lazy_def;
        }
    }

    void update(int node, int start, int end, int l, int r, U val) {
        push(node, start, end);

        if (r < start || end < l) return;

        if (l <= start && end <= r) {
            compose(lazy[node], val);
            push(node, start, end);
            return;
        }

        int mid = (start + end) >> 1;
        update(2 * node, start, mid, l, r, val);
        update(2 * node + 1, mid + 1, end, l, r, val);

        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    T query(int node, int start, int end, int l, int r) {
        push(node, start, end);

        if (r < start || end < l) return def;

        if (l <= start && end <= r) return tree[node];

        int mid = (start + end) >> 1;
        T q1 = query(2 * node, start, mid, l, r);
        T q2 = query(2 * node + 1, mid + 1, end, l, r);

        return merge(q1, q2);
    }

    void range_update(int l, int r, U val) {
        update(1, 0, n - 1, l, r, val);
    }

    T range_query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
//    auto merge = [](NodeSum a, NodeSum b) {
//        return NodeSum(a.val + b.val);
//    };
//
//    auto apply = [](NodeSum &node, ll lazy, int s, int e) {
//        node.val += (e - s + 1) * lazy;
//    };
//
//    auto compose = [](ll &a, ll b) {
//        a += b;
//    };
//    lazy_segment<NodeSum, ll> st(
//            n,
//            NodeSum(), // default
//    0LL,       // lazy default
//    merge,
//    apply,
//    compose
//    );
//    st.build(arr, 1, 0, n - 1);

};

***********************************************************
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























// bool check(vector<vector<int>>&v, int  maxi, int n , int m     ) {
// }
// set<int >adj[maxxx];
// ll ans=0;
// void dfs(ll node , vector<int>&vis,ll parent,bool&cycle ) {
//     vis[node]=1;
//     if(adj[node].size()!=2);
//     for(auto x: adj [node]) {
//         if(!vis[x]) {
//             dfs(x,vis,node,cycle);
//         }else if( x!=parent) {//cout<<x<<"\n";
//
//             cycle=1;
//         }
//     }
//priority_queue<int , vector<int>, greater<int>>pq;

// vector<int>adj[maxxx];
// map<pair<int,int>,int>mpp;
// vector<int>vis(maxxx);
vector<string>v;

vector<int> LPS(vector<int> s){
    int n =s.size();

    vector<int>lps(n,0);
    int len=0;
int i=1;
  while(i<n)  {
        if(s[i]==s[len]){
            len++;
            lps[i]=len;
            i++;
        }else {
            if(len==0) i++;
           else  len=lps[len-1];

        }
    }
    return lps;
}
vector<int>KMP( vector<int> s, vector<int> pattern)
{ vector<int>ans;
    vector<int>lps=LPS(pattern);
    int n =s.size();
    int m=pattern.size();
    int i=0, j=0;
    while(i<n){
        if(pattern[j]==s[i]){
            j++;
            i++;
        }
        if(j==m){
            ans.push_back(i-m);
            j=lps[j-1];
        } else if(i<n&&pattern[j]!=s[i]){
       if(j==0) i++;
       else j=lps[j-1];
    }
        }
    return ans;
}






void solve() {


}



int32_t main() {
  setup();
    std::ios ::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t=1;
    // doo();
 cin>>t ;
    while(t--)  solve();
};