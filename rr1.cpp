#include<iostream>
#include<bits/stdc++.h>
using namespace std;

struct rr {
    int pid;
    int atime;
    int btime;
    int ctime;
    int tat;
    int wt;
    int rt;
    int rem;
    bool start = false;
};

bool comp2(rr &f1, rr &f2){
    return f1.pid < f2.pid;
}

int main(){
    int n, tq;
    cout << "enter number of process and time quantum\n";
    cin >> n >> tq;

    rr* r = new rr[n];

    for(int i = 0; i < n; i++){
        r[i].pid = i + 1;
        cout << "enter at " << i + 1 << endl;
        cin >> r[i].atime;
        cout << "enter btime " << i + 1 << endl;
        cin >> r[i].btime;
        r[i].rem = r[i].btime;
    }

    int curr = 0;
    int comp = 0;

    queue<int> q;
    vector<bool> vis(n, false);

    while(comp < n){

        for(int i = 0; i < n; i++){
            if(!vis[i] && r[i].atime <= curr){
                q.push(i);
                vis[i] = true;
            }
        }

        // If queue empty → CPU idle
        if(q.empty()){
            curr++;
            continue;
        }

        int idx = q.front();
        q.pop();

        // Response Time
        if(!r[idx].start){
            r[idx].rt = curr - r[idx].atime;
            r[idx].start = true;
        }

        // Execute process
        int extime = min(tq, r[idx].rem);
        r[idx].rem -= extime;
        curr += extime;

        // Add new arrivals during execution
        for(int i = 0; i < n; i++){
            if(!vis[i] && r[i].atime <= curr){
                q.push(i);
                vis[i] = true;
            }
        }

        // If completed
        if(r[idx].rem == 0){
            r[idx].ctime = curr;
            r[idx].tat = r[idx].ctime - r[idx].atime;
            r[idx].wt = r[idx].tat - r[idx].btime;
            comp++;
        }
        else{
            q.push(idx);
        }
    }

    sort(r, r + n, comp2);

    cout << "pid\tat\tbt\tct\ttat\twt\trt\n";
    for(int i = 0; i < n; i++){
        cout << r[i].pid << "\t"
             << r[i].atime << "\t"
             << r[i].btime << "\t"
             << r[i].ctime << "\t"
             << r[i].tat << "\t"
             << r[i].wt << "\t"
             << r[i].rt << "\n";
    }

    return 0;
}
