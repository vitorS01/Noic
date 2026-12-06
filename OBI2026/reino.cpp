#include <bits/stdc++.h>
using namespace std;
 
#define int long long
#define rep(i,a,b) for (int i = a; i <= b; i++)
#define per(i,a,b) for (int i = a; i >= b; i--)
#define pii pair<int,int>
#define fi first
#define se second
#define all(v) (v).begin(), (v).end()
#define pb push_back
 
const int MAXN = 1e5 + 10;
const int INF = 1e9 + 4;
const int MOD = 1e9 + 7;
vector<int> g[MAXN];
int n, acc[MAXN], tin[MAXN], tout[MAXN], bit[MAXN], par[MAXN][20], dep[MAXN], tempo;
int clca[MAXN];
vector<array<int,3>> ev[MAXN];
int ans = 0;

void dfs(int u, int p = 1) {
    tin[u] = ++tempo;
    par[u][0] = p;
    for (int &v : g[u]) if(v!=p) {
        acc[u] += acc[v];
        dep[v] = dep[u] + 1;
        dfs(v,u);
    }

    tout[u] = tempo;
}

int sumac(int u) {
    int cntph = acc[u];
    for (int &v : g[u]) if(v!=par[u][0]) {
        cntph += sumac(v);
    }

    ans += clca[u] * cntph;
    ans -= clca[u] * (clca[u]+1)/2;
    return cntph;
}

int lca(int u, int v) {
    if(dep[u]<dep[v]) swap(u,v);

    per(k,19,0) if(dep[par[u][k]] >= dep[v]) u = par[u][k];

    per(k,19,0) {
        if(par[u][k] != par[v][k]) {
            u = par[u][k];
            v = par[v][k];
        }
    }
    if(u!=v) u = par[u][0];
    return u;
}

void upd(int i, int x) {
    for (; i <= n; i+=i&-i) bit[i] += x;
}

int query(int i) {
    int ans = 0;
    for (; i > 0; i-=i&-i) ans += bit[i];
    return ans;
}

void cvert(int u) {
    for(auto &[high, tp,_] : ev[u]) {
        if(tp) {
            upd(high,1);
            ans++;
        }
    }
    
    for(auto &[high, tp, _] : ev[u]) {
        ans -= query(n) - query(high-1);
    }

    for (int &v : g[u]) if (v!=par[u][0]) {
        cvert(v);
    }

    for(auto &[high, tp, _] : ev[u]) {
        if(tp) upd(high,-1);
    }
}

void solve() {
    int q,t; cin >> n >> q >> t;
    vector<pii> edgs;
    rep(i,1,n-1) {
        int u,v; cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    rep(i,1,q) {
        int u,v; cin >> u >> v;
        edgs.pb({u,v});
    }
    dfs(1);
    rep(j,1,19) rep(i,1,n) par[i][j] = par[par[i][j-1]][j-1];

    for(auto &[u,v] : edgs) {
        if(dep[u]>dep[v]) swap(u,v);

        acc[u]++;
        acc[v]++;

        int cur = lca(u,v);
        clca[cur]++;
        acc[cur]--;
        if(cur!=1) acc[par[cur][0]]--;
    }


    sumac(1);
    for (auto &[u,v] : edgs) {
        if(lca(u,v) == u) {
            ev[v].pb({dep[u]+1, 1, 0});
        } else {
            int tmp = dep[lca(u,v)];
            ev[v].pb({tmp+1,0, 0});
            ev[u].pb({tmp+1,0, 0});
        }
    }
    cvert(1);
    rep(i,1,n) ev[i].clear();

    for(auto &[u,v] : edgs) {
        if(lca(u,v)==u) continue;
        if(tin[u] > tin[v]) swap(u,v);

        ev[tin[v]].pb({tin[u],0,0});
        ev[tin[v]].pb({tin[u],tout[u],1});
        ev[tout[v]+1].pb({tin[u],tout[u],2});
    }

    rep(i,1,n) {
        for (auto &[in,out,tp] : ev[i]) {
            if(tp==1) upd(in,1), upd(out+1,-1);
            if(tp==2) upd(in,-1), upd(out+1,1);
        }

        for (auto &[in,out,tp] : ev[i]) {
            if(tp==0) ans -= query(in)-1;
        }

    }

    ans = q*(q-1)/2 - ans;

    if(t==1) cout << ans << '\n';
    else cout << (ans==q*(q-1)/2) << '\n';
}

int32_t main() {
    ios_base::sync_with_stdio(0);cin.tie(nullptr);
    int tt = 1; 
    //cin >> tt;

    while(tt--) solve();
}
