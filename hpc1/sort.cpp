#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

// normal bubble sort cannot be used because of comparison overlaps
// so used the odd even pairs logic
void bubbleSortParallel(vector<int>& arr){
    int n=arr.size();
    for(int i=0;i<n;i++){
        #pragma omp parallel for
        for(int j=(i%2);j<n-1;j+=2){
            if(arr[j]>arr[j+1]){
                swap(arr[j],arr[j+1]);
            }
        }
    }
}

void bubbleSort(vector<int>&arr){
    int n= arr.size();
    for(int i=0;i<n-1;i++){
        bool isSwapped=false;
        for(int j=0;j<n-1-i;j++){
            if(arr[j]>arr[j+1]){
                swap(arr[j],arr[j+1]);
                isSwapped=true;
            }
        }
        if(!isSwapped)break;
    }
}

// merge is used by both llel and simple merge sort
void merge(vector<int>& arr, int l, int m, int r){
    vector<int>temp;
    int i=l, j=m+1;
    while(i<=m && j<=r){
        if(arr[i]<arr[j]){
            temp.push_back(arr[i++]);
        }
        else{
            temp.push_back(arr[j++]);
        }
    }

    while(i<=m){
        temp.push_back(arr[i++]);
    }

    while(j<=r){
        temp.push_back(arr[j++]);
    }

    for(int i=0;i<temp.size();i++){
        arr[i+l]=temp[i];
    }
}

// this is utility fuinction as we want to use only array as arg
void mergeSortUtil(vector<int>& arr, int l, int r){
    if(l<r){
        int mid=l+(r-l)/2;
        mergeSortUtil(arr,l,mid);
        mergeSortUtil(arr,mid+1,r);
        merge(arr,l,mid,r);
    }
}

// simple merge sort
void mergeSort(vector<int>& arr){
    int n=arr.size();
    mergeSortUtil(arr, 0, n-1);
}

// llel merge sort utility
void mergeSortParallelUtil(vector<int>& arr, int l, int r){
    if(l>=r)return;

    if(r-l < 1000){
        // use simple merge sort
        mergeSortUtil(arr,l,r);
        return;
    }

    int m=l+(r-l)/2;

    // OpenMP task:
    // Create separate task/thread for left half sorting
    // One core may process left side
    #pragma omp task shared(arr)
    mergeSortParallelUtil(arr,l,m);

    // OpenMP task:
    // Create separate task/thread for right half sorting
    // Another core may process right side simultaneously
    #pragma omp task shared(arr)
    mergeSortParallelUtil(arr, m+1, r);

    // Wait until both left and right sorting tasks complete
    // Then only merge them
    #pragma omp taskwait
    merge(arr, l ,m,r);
}

// defining the merge Sort parallel function
void mergeSortParallel(vector<int>& arr){
    int n=arr.size();
    // OpenMP:
    // Create team of threads
    #pragma omp parallel
    {
        // Only one thread starts recursive task creation
        // Other threads remain available to execute created tasks
        #pragma omp single
        {
            mergeSortParallelUtil(arr, 0, n-1);
        }
    }
}

void printArr(const vector<int> & arr){
    for(auto it:arr){
        cout<<it<<" ";
    }
    cout<<endl;
}

int main(){
    int n=10000;
    vector<int>arr(n);
    for(int i=0;i<n;i++){
        arr[i]=rand()% 10000;
    }

    double t1,t2;

    t1 = omp_get_wtime();
    vector<int> arrCopy1 = arr;
    bubbleSort(arrCopy1);
    t2 = omp_get_wtime();
    // printArray(arrCopy1);
    cout << "Time taken by sequential bubble sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy2 = arr;
    bubbleSortParallel(arrCopy2);
    t2 = omp_get_wtime();
    // printArray(arrCopy2);
    cout << "Time taken by parallel bubble sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy3 = arr;
    mergeSort(arrCopy3);
    t2 = omp_get_wtime();
    // printArray(arrCopy3);
    cout << "Time taken by sequential merge sort: " << t2 - t1 << " seconds" << endl;

    t1 = omp_get_wtime();
    vector<int> arrCopy4 = arr;
    mergeSortParallel(arrCopy4);
    t2 = omp_get_wtime();
    // printArray(arrCopy4);
    cout << "Time taken by parallel merge sort: " << t2 - t1 << " seconds" << endl;
}