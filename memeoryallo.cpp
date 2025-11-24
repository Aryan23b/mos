#include<iostream>
#include<bits/stdc++.h>

using namespace std;

void print(vector<int> &alloc){
    cout<<"process"<<endl;

    for(int i=0;i<alloc.size();i++){
        cout<<"p"<<i<<"\t";
        if(alloc[i]!=-1){
            cout<<alloc[i];
        }else{
            cout<<"not alloc";
        }
        cout<<endl;
    }
    cout<<endl;
}

void firstfit(vector<int> blocksize,vector<int> processsize ){
    int m=blocksize.size();
    int n=processsize.size();

    vector<int>alloc(n,-1);
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(blocksize[j]>=processsize[i]){
                alloc[i]=j;
                blocksize[j]-=processsize[i];
                break;
            }

        }
    }

    print(alloc);

}

void bestfit(vector<int> blocksize,vector<int> processsize ){
    int m=blocksize.size();
    int n=processsize.size();

    vector<int>alloc(n,-1);

    for(int i=0;i<n;i++){
        int bestidx=-1;
        for(int j=0;j<m;j++){
            if(blocksize[j]>= processsize[i]){
                if(bestidx ==-1 || blocksize[j]<blocksize[bestidx]){
                    bestidx=j;
                }
            }
        }

        if(bestidx!=-1){
            alloc[i]=bestidx;
            blocksize[bestidx]-=processsize[i];
        }
    }

    print(alloc);
}


void worstfit(vector<int> blocksize,vector<int> processsize ){
    int m=blocksize.size();
    int n=processsize.size();

    vector<int>alloc(n,-1);

    for(int i=0;i<n;i++){
        int widx=-1;
        for(int j=0;j<m;j++){
            if(widx==-1 || blocksize[j]> blocksize[widx]){
                widx=j;
            }
        }
        if(widx!=-1){
            alloc[i]=widx;
            blocksize[widx]-=processsize[i];
        }
    }
    print(alloc);

}

void nextfit(vector<int> blocksize,vector<int> processsize ){
    int m=blocksize.size();
    int n=processsize.size();

    vector<int>alloc(n,-1);
    int last=0;

    for(int i=0;i<n;i++){
        int j=last;
        bool allocated=false;

        while(true){
            if(blocksize[j]>=processsize[i]){
                alloc[i]=j;
                blocksize[j]-=processsize[i];
                last=j;
                allocated=true;
                break;
            }

            j=(j+1)%m;
            if(j==last) break;
        }
    }

    print(alloc);
}


int main(){

    vector<int> blocksize = {100, 500, 200, 300, 600};
    vector<int> processsize = {212, 417, 112, 426};

    firstfit(blocksize, processsize);
    bestfit(blocksize, processsize);
    worstfit(blocksize, processsize);
    nextfit(blocksize, processsize);

}