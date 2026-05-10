#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

class Graph{
    int v;
    vector<vector<int>> adj;

    public:

    Graph(int v){
        this->v = v;
        adj.resize(v);
    }

    void addEdge(int u, int v){
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void dfs(int node){
        vector<int> visited(v,false);
        dfsUtil(node, visited);
    }

    void dfsParallel(int node){
        vector<int> visited(v,0);
        visited[node] = 1;

        // Create thread team
        #pragma omp parallel
        {
            // Only one thread starts DFS
            // Other threads execute created tasks
            #pragma omp single
            {
                // Create first DFS task
                #pragma omp task shared(visited)
                dfsUtilParallel(node, visited);
            }
        }
    }

    void bfs(int node){
        vector<int> visited(v,0);
        bfsUtil(node, visited);
    }

    void bfsParallel(int node){
        vector<int> visited(v,0);
        bfsUtilParallel(node, visited);
    }

    private:

    void dfsUtil(int node, vector<int>& visited){
        visited[node] = 1;

        for(auto neighbour: adj[node]){
            if(!visited[neighbour]){
                visited[neighbour] = 1;
                dfsUtil(neighbour, visited);
            }
        }
    }

    void dfsUtilParallel(int node, vector<int>& visited){

        for(auto nbr: adj[node]){
            if(!visited[nbr]){

                bool spawn_task = false;

                // Only one thread can mark visited at a time
                // Prevents duplicate DFS tasks
                #pragma omp critical
                {
                    if(!visited[nbr]){
                        visited[nbr] = 1;
                        spawn_task = true;
                    }
                }

                if(spawn_task){

                    // Explore neighbour in parallel task
                    #pragma omp task shared(visited)
                    dfsUtilParallel(nbr, visited);
                }
            }
        }

        // Wait for child DFS tasks to finish
        #pragma omp taskwait
    }

    void bfsUtil(int node, vector<int>& visited){
        queue<int> q;
        q.push(node);
        visited[node] = 1;

        while(!q.empty()){
            auto front = q.front();
            q.pop();

            for(auto& nbr: adj[front]){
                if(!visited[nbr]){
                    visited[nbr] = 1;
                    q.push(nbr);
                }
            }
        }
    }

    void bfsUtilParallel(int node, vector<int>& visited){

        // current level nodes
        vector<int> current;
        current.push_back(node);
        visited[node] = 1;

        while(!current.empty()){

            // next level nodes
            vector<int> next;

            // Process current level in parallel
            #pragma omp parallel for
            for(int i=0; i<current.size(); i++){

                int node = current[i];

                for(int nbr: adj[node]){

                    if(!visited[nbr]){

                        // Safe update of visited + next vector
                        // Prevent duplicate insertion
                        #pragma omp critical
                        {
                            if(!visited[nbr]){
                                visited[nbr] = 1;
                                next.push_back(nbr);
                            }
                        }
                    }
                }
            }

            // Move to next level
            current = next;
        }
    }
};

int main(){

    int v = 2000;
    Graph *obj = new Graph(v);

    srand(42);

    for(int i=0; i<v; i++){
        for(int j=0; j<150; j++){
            int nbr = rand() % v;

            if(nbr != i){
                obj->addEdge(i, nbr);
            }
        }
    }

    cout<<"Ans: "<<endl;

    double t1, t2;

    t1 = omp_get_wtime();
    obj->dfsParallel(0);
    t2 = omp_get_wtime();
    cout<<"Time taken by parallel DFS: "<<t2-t1<<" seconds"<<endl;

    t1 = omp_get_wtime();
    obj->bfsParallel(0);
    t2 = omp_get_wtime();
    cout<<"Time taken by parallel BFS: "<<t2-t1<<" seconds"<<endl;

    t1 = omp_get_wtime();
    obj->dfs(0);
    t2 = omp_get_wtime();
    cout<<"Time taken by sequential DFS: "<<t2-t1<<" seconds"<<endl;

    t1 = omp_get_wtime();
    obj->bfs(0);
    t2 = omp_get_wtime();
    cout<<"Time taken by sequential BFS: "<<t2-t1<<" seconds"<<endl;

    return 0;
}