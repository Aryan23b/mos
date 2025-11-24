#include<iostream>
#include<bits/stdc++.h>

using namespace std;

struct fcfs
{
    int pid;
    int atime;
    int btime;
    int ctime;
    int tat;
    int wt;
    int rt;
};

bool comp1(fcfs &f1,fcfs &f2){
    if(f1.atime==f2.atime)return f1.pid<f2.pid;
    return f1.atime<f2.atime;
}


bool comp2(fcfs &f1,fcfs &f2){
    return f1.pid<f2.pid;  
}


int main(){
    int n;
    cout<<"enter number of process"<<endl;
    cin>>n;

    fcfs *f=new fcfs[n];
    int curr=0;

    for(int i=0;i<n;i++){
        f[i].pid=i+1;
        cout<<"enter atime"<<endl;
        cin>>f[i].atime;
        cout<<"enter btime"<<endl;
        cin>>f[i].btime;
    }
    sort(f,f+n,comp1);

    for(int i=0;i<n;i++){
        if(curr<f[i].atime){
            curr=f[i].atime;
        }

        curr+=f[i].btime;
        f[i].ctime=curr;
        f[i].tat=f[i].ctime-f[i].atime;

        f[i].wt=f[i].tat-f[i].btime;
        f[i].rt=f[i].wt;
    }


    sort(f,f+n,comp2);

    cout<<"pid\tat\tbt\tct\ttat\twt\trt\t"<<endl;

    for(int i=0;i<n;i++){
        cout<< f[i].pid <<"\t"
        <<f[i].atime<<"\t"
        <<f[i].btime<<"\t"
        <<f[i].ctime<<"\t"
        <<f[i].tat<<"\t"
        <<f[i].wt<<"\t"
        <<f[i].rt<<"\t"<<endl; 
    }
}