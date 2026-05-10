#include <bits/stdc++.h>
#include <omp.h>
#include <chrono>
using namespace std;
using namespace std::chrono;

// added artificial work as without it the efforts for creation of thread is greater than imporvement due to multi threading
// easier and works

class Node
{
public:
    int value;
    Node *left;
    Node *right;

    Node(int value)
    {
        this->value = value;
        left = NULL;
        right = NULL;
    }
};

Node *generateTree(int values[], int length)
{
    if (length == 0) return NULL;

    Node *treeNodes[length];

    for (int i = 0; i < length; i++)
    {
        if (values[i] != -1)
            treeNodes[i] = new Node(values[i]);
        else
            treeNodes[i] = NULL;
    }

    int parent = 0;
    int child = 1;

    while (child < length)
    {
        if (treeNodes[parent] != NULL)
        {
            treeNodes[parent]->left = treeNodes[child++];

            if (child < length)
                treeNodes[parent]->right = treeNodes[child++];
        }
        parent++;
    }

    return treeNodes[0];
}

// Artificial work per node
// Makes parallel execution meaningful
void doWork()
{
    volatile double temp = 0;

    for(int i=0; i<1000; i++)
    {
        temp += sqrt(i);
    }
}

// Sequential BFS
void bfs(Node *root)
{
    if (!root) return;

    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        Node *node = q.front();
        q.pop();

        doWork();

        if (node->left) q.push(node->left);
        if (node->right) q.push(node->right);
    }
}

// Parallel BFS
void bfsParallel(Node *root)
{
    if (!root) return;

    vector<Node *> current;
    current.push_back(root);

    while (!current.empty())
    {
        vector<Node *> next;

        // Process current level in parallel
        #pragma omp parallel for
        for (int i = 0; i < current.size(); i++)
        {
            Node *node = current[i];

            doWork();

            // Safe shared write
            #pragma omp critical
            {
                if (node->left) next.push_back(node->left);
                if (node->right) next.push_back(node->right);
            }
        }

        current = next;
    }
}

// Sequential DFS
void dfs(Node *root)
{
    if (!root) return;

    doWork();

    dfs(root->left);
    dfs(root->right);
}

// Parallel DFS helper
void dfsParallelUtil(Node *root)
{
    if (!root) return;

    doWork();

    // left subtree task
    #pragma omp task
    dfsParallelUtil(root->left);

    // right subtree task
    #pragma omp task
    dfsParallelUtil(root->right);

    // wait for child tasks
    #pragma omp taskwait
}

// Parallel DFS
void dfsParallel(Node *root)
{
    if (!root) return;

    // create thread pool
    #pragma omp parallel
    {
        // one thread starts recursion
        #pragma omp single
        {
            dfsParallelUtil(root);
        }
    }
}

int main()
{
    // Large tree
    int n = 200000;

    int *values = new int[n];

    for(int i=0; i<n; i++)
    {
        values[i] = i + 1;
    }

    Node *root = generateTree(values, n);

    double t1, t2;

    t1 = omp_get_wtime();
    bfs(root);
    t2 = omp_get_wtime();
    cout << "Sequential BFS: " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    bfsParallel(root);
    t2 = omp_get_wtime();
    cout << "Parallel BFS: " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    dfs(root);
    t2 = omp_get_wtime();
    cout << "Sequential DFS: " << t2 - t1 << " seconds\n";

    t1 = omp_get_wtime();
    dfsParallel(root);
    t2 = omp_get_wtime();
    cout << "Parallel DFS: " << t2 - t1 << " seconds\n";

    delete[] values;

    return 0;
}