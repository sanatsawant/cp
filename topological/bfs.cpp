
#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back

int n,m;
vector<vector<int>> g;
vector<int> indegree;

void kahn(){
    queue<int> q;
    vector<int> topo;

    for(int i=1;i<=n;i++){
        if(indegree[i]==0) q.push(i);
    }

    while(!q.empty()){
        int x=q.front();
        q.pop();

        topo.pb(x);

        for(auto& child:g[x]){
            indegree[child]--;

            if(indegree[child]==0){
                q.push(child);
            }
        }
    }

    if(topo.size()!=n){
        cout<<"Cycle exists\n";
        return;
    }

    for(auto& x:topo) cout<<x<<' ';
    cout<<'\n';
}

void solve(){
    cin>>n>>m;

    g.assign(n+1,{});
    indegree.assign(n+1,0);

    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;

        g[u].pb(v);
        indegree[v]++;
    }

    kahn();
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
}
