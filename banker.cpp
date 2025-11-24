#include<bits/stdc++.h>
#include<iostream>
#include<windows.h>

using namespace std;

int main(){
    int m=3,n=5;

    vector<vector<int>> alloc = {{0, 0, 1}, // P0 
                                 {3, 0, 0}, // P1
                                 {1, 0, 1}, // P2
                                 {2, 3, 2}, // P3
                                 {0, 0, 3}}; // P4

    vector<vector<int>> maxi = {{7, 6, 3}, // P0 
                                {3, 2, 2}, // P1
                                {8, 0, 2}, // P2
                                {2, 1, 2}, // P3
                                {5, 2, 3}}; // P4

    vector<int> avail = {2, 3, 2};
    vector<bool>fin(n,false);
    vector<int>ans(n);
    int idx=0;
    int fincnt=0;

    vector<vector<int>> need(n,vector<int>(m));

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            need[i][j]=maxi[i][j]-alloc[i][j];
        }
    }


    while(fincnt<n){
        bool more=false;
        for(int i=0;i<n;i++){
            if(fin[i]==false){
                bool canrun=true;
                for(int j=0;j<m;j++){
                    if(need[i][j]>avail[j]){
                        canrun=false;
                        break;
                    }
                }

                if(canrun){
                    ans[idx]=i;
                    idx++;
                    for(int k=0;k<m;k++){
                        avail[k]+=alloc[i][k];
                    }

                    fin[i]=true;
                    fincnt++;
                    more=true;
                }
            }
        } 

        if(!more){
            cout<<"not safe sequence"<<endl;
        }
    }
    cout<<"safe sequence is: "<<endl;

    for(int i=0;i<n;i++){
        cout<<"process:"<<ans[i]<<" ";
    }
   
    cout<<endl;
}
