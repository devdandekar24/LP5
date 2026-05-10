#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

void min_seq(vector<int>& arr){
    int mini=INT_MAX;
    int n=arr.size();
    for(auto &it:arr){
        if(it<mini){
            mini=it;
        }
    }
}

void min_par(vector<int> & arr){
    int mini=INT_MAX;
    int n=arr.size();

    #pragma omp parallel for reduction(min:mini)
    for(auto& it:arr){
        if(it<mini){
            mini=it;
        }
    }
}

// MAX ELEMENT
void max_seq(vector<int>& arr){
    int maxx=INT_MIN;
    int n=arr.size();
    for(auto &it:arr){
        if(it>maxx){
            maxx=it;
        }
    }
}

void max_par(vector<int> & arr){
    int maxx=INT_MIN;
    int n=arr.size();

    #pragma omp parallel for reduction(max:maxx)
    for(auto& it:arr){
        if(it>maxx){
            maxx=it;
        }
    }
}

// SUM
long long sum_seq(vector<int>& arr){
    long long sum=0;
    int n=arr.size();
    for(int i=0;i<n;i++){
        sum+=arr[i];
    }
    return sum;
}

long long sum_par(vector<int>& arr){
    long long sum=0;
    int n=arr.size();

    #pragma omp parallel for reduction(+:sum)
    for(int i=0;i<n;i++){
        sum+=arr[i];
    }

    return sum;
}

double avg_seq(vector<int>& arr){
    double ans=0;
    int n=arr.size();
    ans= sum_seq(arr)/n;
    return ans;
}

double avg_par(vector<int>& arr){
    double ans=0;
    int n=arr.size();
    ans= sum_par(arr)/n;
    return ans;
}

int main()
{
    int n = 1e7;
    vector<int> arr(n);

    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100000;

    double t1, t2;

    t1 = omp_get_wtime();
    min_seq(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by sequential min: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    min_par(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by parallel min: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    max_seq(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by sequential max: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    max_par(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by parallel max: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    sum_seq(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by sequential sum: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    sum_par(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by parallel sum: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    avg_seq(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by sequential avg: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    avg_par(arr);
    t2 = omp_get_wtime();
    cout << "Time taken by parallel avg: " << t2 - t1 << " seconds" << endl;
}