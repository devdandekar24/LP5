#include <iostream>
#include <omp.h>
#include <string>
#include <cmath>
using namespace std;

// shared and private memory between threads
// to run : g++ -fopenmp input.cpp -o output
// output

int main() {
    // omp paralerl - > parallel region
    // critical -> 1 thread at a time
    // single -> first thread to arrive does task
    // master -> takes zero thread, its like use this particular thread for this particular task
 
    // the variable here is shared
    // int x;
    #pragma omp parallel

    {
        // int y  ( this is private to particular thread )

        #pragma omp critical
        {
            cout << "Thread " << omp_get_thread_num() << "\n";
        }
    }
    return 0;
}

// FOR LOOP EXAMPLE

// const double PI=M_PI;
// int main(int argc, char* argv[]){
//     int N= stoi(argv[1]);
//     double sum=0;
//     #pragma omp parallel
//     {
//         #pragma omp for
//         for(int m=0;m<N;m++){
//             sum+= sin(PI*double(m)/N);
//         }
//     }
//     cout<<"Answer"<<PI*sum/N<<endl;
// }