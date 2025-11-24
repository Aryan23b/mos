#include<iostream>
#include<bits/stdc++.h>

using namespace std;


struct srtf
{
    int pid;
    int atime;
    int btime;
    int ctime;
    int tat;
    int wt;
    int rt;
    int remt;
    bool start=false;
    bool iscomp=false;

};

bool comp2(srtf &f1, srtf& f2){
    return f1.pid<f2.pid;
}

int main(){
    int n;
    cout<<"enter number of process"<<endl;
    cin>>n;

    srtf *s1=new srtf[n];

    for(int i=0;i<n;i++){
        s1[i].pid=i+1;

        cout<<"enter at"<<i+1<<endl;
        cin>>s1[i].atime;

        cout<<"enter btime"<<i+1<<endl;
        cin>>s1[i].btime;

        s1[i].remt=s1[i].btime;
    }

    int curr=0;
    int comp=0;

    while(comp<n){
        int idx=-1;
        int mini=INT_MAX;


        for(int i=0;i<n;i++){

            if(s1[i].iscomp==false && s1[i].atime<=curr){
                if(s1[i].remt<mini){
                    idx=i;
                    mini=s1[i].remt;
                }else if(s1[i].remt==mini && s1[i].pid<s1[idx].pid){
                    idx=i;
                }
            }
        }

            if(idx==-1){
                curr++;
                continue;
            }

            if(s1[idx].start==false){
                s1[idx].start=true;
                s1[idx].rt=curr-s1[idx].atime;
            }

        s1[idx].remt--;
        curr++;
        
        if(s1[idx].remt==0){
           s1[idx].ctime=curr;
            s1[idx].tat=s1[idx].ctime-s1[idx].atime;
            s1[idx].wt=s1[idx].tat-s1[idx].btime;
            s1[idx].iscomp=true;
            comp++; 
        }    
    }

    sort(s1,s1+n,comp2);
        cout<<"pid\tat\tbt\tct\ttat\twt\trt"<<endl;


    for(int i=0;i<n;i++){
        cout<<s1[i].pid<<"\t"
        <<s1[i].atime<<"\t"
        <<s1[i].btime<<"\t"
        <<s1[i].ctime<<"\t"
        <<s1[i].tat<<"\t"
        <<s1[i].wt<<"\t"
        <<s1[i].rt<<"\t"<<endl;

    }
}
