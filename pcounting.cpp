#include<iostream>
#include<bits/stdc++.h>
#include<windows.h>

using namespace std;


struct process{
    int pid;

    process(int id){
        pid=id;
    }
};

struct counting{
    int val;
    queue<process>q;

    counting(int v){
        val=v;
    }
};


void block(process &p){
    Sleep(1000);
    cout<<"process "<<p.pid<<" is blocked"<<endl;
}

void wakeup(process &p){
    cout<<"process "<<p.pid<<" is releasing"<<endl;
    _sleep(500);
}

void p(counting &s,process &p){
    s.val--;

    cout<<"process "<<p.pid<<" is entering val "<<s.val<<endl;

    if(s.val<0){
        s.q.push(p);
        block(p);
    }else{
        cout<<"process "<<p.pid<<" is entered critical section"<<endl;
    }
}


void  v(counting &s1){
    s1.val++;
    cout<<"signal value "<<s1.val<<endl;

    if(s1.val<=0){

        process p=s1.q.front();
        s1.q.pop();
        wakeup(p);
    }

}

int main(){

    counting s(2);

    process p1(1),p2(2),p3(3);

    p(s,p1);
    p(s,p2);
    p(s,p3);

    v(s);
    v(s);
    v(s);

    return 0;
}