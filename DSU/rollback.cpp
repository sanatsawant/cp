struct dsu{
    vector<int> par,sz;
    vector<pair<int,int>> history;

    void init(int n){
        par.resize(n+1);
        sz.assign(n+1,1);
        iota(par.begin(),par.end(),0);
        history.clear();
    }

    void Union(int u,int v){
        u=find(u);
        v=find(v);

        if(u!=v){
            if(sz[u]<sz[v]) swap(u,v);

            // Save the changes before performing union
            // v = node whose parent will change
            // sz[u] = old size of the larger component
            history.push_back({v,sz[u]});

            par[v]=u;
            sz[u]+=sz[v];
        }
    }

    int find(int u){
        if(par[u]==u) return u;
        return find(par[u]); // No path compression for easy rollback
    }

    void rollback(int version){
        // Undo all successful unions performed after this snapshot/version
        while(history.size()>version){
            auto [v,old_sizeu]=history.back();
            history.pop_back();

            int u=par[v];

            // Restore the original parent and component size
            par[v]=v;
            sz[u]=old_sizeu;
        }
    }
};


// <----USAGE---->
// Save the current DSU state (snapshot)
int version=t.history.size();

t.Union(u,v);

// If the union needs to be rejected, restore the saved state
t.rollback(version);
