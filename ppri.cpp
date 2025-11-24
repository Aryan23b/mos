#include<iostream>
#include<bits/stdc++.h>

using namespace std;

struct ppri
{
    int pid;
    int atime;
    int btime;
    int pr;      
    int ctime;
    int tat;
    int wt;
    int rt;
    int rem;
    bool start=false;
    bool iscomp=false;
};

bool cmp(const ppri &p1,const ppri &p2){
    return p1.pid<p2.pid;
}


int main(){

    int n;
    cout<<"enter number of process"<<endl;
    cin>>n;

    ppri *p=new ppri[n];

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;

        cout << "Enter arrival time of P" << i + 1 << ": ";
        cin >> p[i].atime;

        cout << "Enter burst time of P" << i + 1 << ": ";
        cin >> p[i].btime;

        cout << "Enter priority of P" << i + 1 << ": ";
        cin >> p[i].pr;

        

        p[i].rem=p[i].btime;

    }

    int comp=0;
    int curr=0;

    while(comp<n){
        int idx=-1;
        int mpri=INT_MIN;

        for(int i=0;i<n;i++){
            if(p[i].iscomp==false && p[i].atime<=curr){
                if (p[i].pr > mpri) {
                    mpri = p[i].pr;
                    idx = i;
                }
                else if (p[i].pr == mpri && p[i].pid < p[idx].pid) {
                    idx = i;
                }
            }
        }

        if(idx==-1){
            curr++;
            continue;
        }

        if(!p[idx].start){
            p[idx].rt=curr-p[idx].atime;
            p[idx].start=true;
        }

        p[idx].rem--;
        curr++;

        if(p[idx].rem==0){
            p[idx].ctime=curr;
            p[idx].tat=p[idx].ctime-p[idx].atime;
            p[idx].wt=p[idx].tat-p[idx].btime;
            comp++;
            p[idx].iscomp=true;
        }
    }

    sort(p,p+n,cmp);

    cout << "\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].pid   << "\t"
             << p[i].atime << "\t"
             << p[i].btime << "\t"
             << p[i].pr    << "\t"
             << p[i].ctime << "\t"
             << p[i].tat   << "\t"
             << p[i].wt    << "\t"
             << p[i].rt    << "\n";
    }
}
