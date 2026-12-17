#include<iostream>
#include<vector>
using namespace std;
//we are gonna use kruskals to get the mst wieghts becasue in this time we wont be sorting the edges
//casue they are unwieghted



//n COMPONENTS WILL REQUIRE N-1 EDGES
class MyDSU {
    // define your DSU
    vector<int> rank, parent, size;

public:
    MyDSU(int n) {
        // code here
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {

        // code here
        if (x == parent[x])
            return x;
        return parent[x] = find(parent[x]);
    }

    void unionSet(int x, int y) {
        // code here

        int ulp_x = find(x);
        int ulp_y = find(y);
        if (ulp_x == ulp_y)
            return;

        if (rank[ulp_x] < rank[ulp_y]) {
            parent[ulp_x] = ulp_y;
        } else if (rank[ulp_x] > rank[ulp_y]) {
            parent[ulp_y] = ulp_x;
        } else {
            parent[ulp_y] = ulp_x;
            rank[ulp_x]++;
        }
    }
    // union by size
    void unionBySize(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v)
            return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        } else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }

    // to check number of components
    int components(int n) {
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (parent[i] == i)
                cnt++; // parent[i]==i i meaning of a component
        }
        return cnt;
    }
};

class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        // if(n-1!=connections.size())return -1;//ie enough cables are not
        // present

        MyDSU ds(n);
        int extra = 0;
        // finding out extra edges
        for (const auto& it : connections) {
            int u = it[0];
            int v = it[1];

            if (ds.find(u) != ds.find(v)) {
                ds.unionBySize(u, v);
            } else {
                extra++;
            }
        }

        int comp = ds.components(n);

        if (comp - 1 <= extra) {
            return comp - 1;
        } else {//the above were commented out because it was hardcoded 
            return -1;
        }
    }
};


//claude
class MyDSU {
    // define your DSU
    vector<int> rank, parent, size;

public:
    MyDSU(int n) {
        // code here
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {

        // code here
        if (x == parent[x])
            return x;
        return parent[x] = find(parent[x]);
    }

    void unionSet(int x, int y) {
        // code here

        int ulp_x = find(x);
        int ulp_y = find(y);
        if (ulp_x == ulp_y)
            return;

        if (rank[ulp_x] < rank[ulp_y]) {
            parent[ulp_x] = ulp_y;
        } else if (rank[ulp_x] > rank[ulp_y]) {
            parent[ulp_y] = ulp_x;
        } else {
            parent[ulp_y] = ulp_x;
            rank[ulp_x]++;
        }
    }
    // union by size
    void unionBySize(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v)
            return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        } else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }

    // to check number of components
    int components(int n) {
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (parent[i] == i)
                cnt++; // parent[i]==i i meaning of a component
        }
        return cnt;
    }
};

class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
    if (connections.size() < n - 1) return -1;

    MyDSU ds(n);
    int comp = n;

    for (const auto& it : connections) {
        if (ds.find(it[0]) != ds.find(it[1])) {
            ds.unionBySize(it[0], it[1]);
            comp--;   // each successful union merges two components
        }
    }

    return comp - 1;
}
};

