struct dsu{
    vector<int> par,sz;

    void init(int n){
        par.resize(n+1);
        sz.assign(n+1,1);
        iota(par.begin(),par.end(),0);

    }

    void Union(int u,int v){
        u=find(u);
        v=find(v);

        if(u!=v){
            if(sz[u]<sz[v]) swap(u,v);

            par[v]=u;
            sz[u]+=sz[v];
        }
    }

    int find(int u){
        if(par[u]==u) return u;
        return par[u]=find(par[u]); 
    }

};
