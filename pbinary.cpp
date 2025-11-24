#include<bits/stdc++.h>
#include<iostream>

using namespace std;

struct process{
    int pid;
    process(int id){
        pid=id;
    }
};

struct binary{
    int val;
    queue<process*>q;

    binary(int v){
        val=v;
    }
};

void block(process &p){
    _sleep(1000);
    cout<<"process "<<p.pid<<" is blocked"<<endl;
}

void wakeup(process &p){
    cout<<"process  "<<p.pid<<" is wake up"<<endl;
}

void wait(binary &s,process &p){
    _sleep(1000);
    cout<<"process "<<p.pid<<" is checking lock"<<endl;

    if(s.val==1){
        s.val=0;
        cout<<"lock  acquired"<<endl;
    }else {
        cout<<"lock is not available"<<endl;
        block(p);
    }
}

void signal(binary &s, process &p){

    cout<<"process  "<<p.pid<<" is releasing lock"<<endl;

    s.val=1;
    wakeup(p);

}


int main(){

    binary b(1);

    process p1(1),p2(2),p3(3);

    wait(b,p1);
    wait(b,p2);
    wait(b,p3);

    signal(b,p1);
    signal(b,p2);
    signal(b,p3);

    return 0;

}
