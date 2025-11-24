#include<iostream>
#include<bits/stdc++.h>

using namespace std;

int mru(vector<int> &page, int n, int cap) {

    unordered_set<int> s;       // stores current pages
    unordered_map<int,int> last; // stores last used index

    int faults = 0;

    for(int i = 0; i < n; i++) {

        // Case 1: Frame not full
        if(s.size() < cap) {

            if(s.find(page[i]) == s.end()) {
                s.insert(page[i]); 
                faults++;
            }

            last[page[i]] = i;
        }

        // Case 2: Frame full
        else {

            // Page miss
            if(s.find(page[i]) == s.end()) {

                // Find MRU page → max last use index
                int mx = -1;
                int mru_page = -1;

                for(auto x : last) {
                    if(x.second > mx) {
                        mx = x.second;
                        mru_page = x.first;
                    }
                }

                // Replace MRU page
                s.erase(mru_page);
                s.insert(page[i]);

                faults++;
            }

            last[page[i]] = i;
        }
    }

    return faults;
}

int lru(vector<int> &page,int n,int cap){

    unordered_map<int,int>lidx;
    unordered_set<int>s;

    int fault=0;


    for(int i=0;i<n;i++){
        if(s.size()<cap){
            if(s.find(page[i])==s.end()){
                s.insert(page[i]);
                fault++;
            }

            lidx[page[i]]=i;
        }
        else{
            if(s.find(page[i])==s.end()){
                int lrui=INT_MAX;
                int val;
                for(auto i:lidx){
                    if(i.second<lrui){
                        lrui=i.second;
                        val=i.first;
                    }
                }

                s.erase(val);

                s.insert(page[i]);

                fault++;

            }
            lidx[page[i]]=i;

        }
    }
    return fault;
}

int fifo(vector<int> &page,int n,int cap){
    unordered_set<int>s; //window

    queue<int> idx; //for fifo
    int fault=0;

    for(int i=0;i<n;i++){
        if(s.size()<cap){
            if(s.find(page[i])==s.end()){
                s.insert(page[i]);

                fault++;
                idx.push(page[i]);
            }
        }
        else{
            if(s.find(page[i])==s.end()){
                int val=idx.front();
                idx.pop();
                s.erase(val);
                s.insert(page[i]);

                idx.push(page[i]);

                fault++;
            }
        }
    }
    return fault;
}


int main(){
    vector<int> page= {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
    int n=page.size();
    int cap=4;
    cout<<lru(page,n,cap)<<endl;

    cout<<mru(page,n,cap)<<endl;
    cout<<fifo(page,n,cap);

}