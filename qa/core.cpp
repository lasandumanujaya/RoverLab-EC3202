#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <iostream>
#include <random>
#include <set>
#include <vector>
#include <queue>
using namespace std;

extern "C" int command(int, int);
extern "C" int readState(int, int);

static int r(int key, int pos=0) { return readState(key,pos); }
static vector<int> list(int k) {
    vector<int> out;
    for(int i=0;i<r(k);i++) out.push_back(r(k+1,i));
    return out;
}
static int countTests;
static vector<int> path(int src,int dest) {
    int back[26]={};
    back[src]=-1;
    queue<int> q;
    q.push(src);
    while(!q.empty()){
        int v=q.front();q.pop();
        if(v==dest){
            vector<int> p;
            for(int x=dest;x!=src;x=back[x]) p.push_back(x);
            reverse(p.begin(),p.end());
            return p;
        }
        for(int w:{v+1,v+5,v-1,v-5}){
            if(w<1||w>25||back[w]||r(7,w)||abs((w-1)%5-(v-1)%5)+abs((w-1)/5-(v-1)/5)!=1) continue;
            back[w]=v; q.push(w);
        }
    }
    return {};
}
static void invariants() {
    countTests++;
    const auto route=list(1), queue=list(3), history=list(5), inorder=list(11), planned=list(18);
    assert(!route.empty()&&route[0]==1&&route.size()<=25);
    assert(set<int>(route.begin(),route.end()).size()==route.size());
    for(int v:route) assert(v>=1&&v<=25);
    assert(!history.empty()&&history.size()<=625&&history[0]==1&&history.back()==r(0));
    int target=1,prev=0;
    for(int v: history){
        assert(v>=1&&v<=25&&!r(7,v));
        if(prev)assert(abs((v-1)%5-(prev-1)%5)+abs((v-1)/5-(prev-1)/5)==1);
        if(target<int(route.size())&&v==route[target]) ++target;
        prev=v;
    }
    assert(r(17)==target);
    assert(r(13)==(target==int(route.size())?0:route[target]));
    vector<int> expected={r(0)};
    for(int i=target;i<int(route.size());i++) {
        auto p=path(expected.back(),route[i]);
        if(p.empty()) break;
        expected.insert(expected.end(),p.begin(),p.end());
    }
    assert(planned==expected);
    assert(r(14)==(expected.size()>=2?expected[1]:0));
    assert(queue.size()<=32);
    for(int cm:queue) assert(cm>=0&&cm<=999);
    vector<int> obs,visit;
    for(int x=1;x<=25;x++) if(r(7,x)) obs.push_back(x);
    function<void(int,int,int)> check=[&](int x,int low,int high){
        if(!x)return;
        assert(x>low&&x<high&&r(7,x));
        check(r(9,x),low,x);visit.push_back(x);check(r(10,x),x,high);
    };
    check(r(8),0,26);
    assert(obs==inorder&&obs==visit);
}
static int cmd(int op,int arg=0,int expect=-1){
    int v=command(op,arg);
    if(expect!=-1&&v!=expect){
        cerr << "unexpected status for " << op << "/" << arg << ": " << v << " vs " << expect << " test " << countTests << endl;
        abort();
    }
    invariants();
    return v;
}
int main(){
    cmd(0);assert(r(0)==1&&r(15)==-1);
    cmd(4,0,8);cmd(6,0,6);cmd(7,0,9);
    cmd(1,25,0);assert(r(18)==9&&r(14)==2);cmd(1,25,10);
    cmd(3,-1,11);cmd(3,1000,11);cmd(5,1,13);
    for(int x:{75,50,21,51,20,0})cmd(3,x,0);
    cmd(6,0,1);cmd(6,0,2);cmd(6,0,2);cmd(6,0,1);
    assert(r(0)==5&&r(14)==10);
    cmd(6,0,3);assert(r(0)==5&&r(7,10)&&r(16)==10&&r(15)==20);
    cmd(6,0,13);assert(!r(7,4)&&r(0)==5&&r(15)==0);
    cmd(5,10,0);cmd(3,32);cmd(4,0,5);cmd(6,0,2);
    cmd(7,0,15);assert(r(0)==5);
    cmd(8);assert(r(0)==1&&r(3)==0&&r(15)==-1);
    cmd(5,2);cmd(5,6);cmd(3,120);cmd(6,0,7);assert(r(3)==1);
    cmd(5,2);cmd(6,0,1);assert(r(3)==0);
    cmd(3,80);cmd(2,25);assert(r(0)==1&&r(3)==1&&r(7,6));
    cmd(2,25,14);cmd(2,1,13);
    cmd(9);assert(list(1)==vector<int>({1,3,13,15,25}));
    assert(list(11)==vector<int>({7,9,17,21})&&r(8)==17&&r(9,17)==7&&r(10,17)==21);
    cmd(6,0,1);cmd(6,0,2);assert(r(0)==3&&r(13)==13);
    cmd(6,0,3);assert(r(7,8)&&r(0)==3);
    cmd(7,0,15);assert(r(0)==2&&r(13)==3);
    for(int i=0;i<50&&r(13);i++)cmd(6);
    assert(r(0)==25&&r(13)==0);
    cmd(6,0,6);cmd(7,0,15);assert(r(13)==25);
    cmd(0);
    for(int i=2;i<=25;i++)cmd(1,i,0);
    cmd(1,25,10);
    for(int i=0;i<32;i++)cmd(3,i,0);
    cmd(3,7,12);
    for(int i=0;i<30;i++){
        cmd(4);
        assert(r(15)==i);
        if(i<=20&&r(16))cmd(5,r(16));
    }
    for(int i=32;i<62;i++)cmd(3,i,0);
    assert(r(4,0)==30&&r(4,31)==61);
    cmd(0);
    for(int i=2;i<=25;i++)cmd(5,i,0);
    for(int i=2;i<=25;i++)cmd(5,i,0);
    mt19937 gen(20261226);
    const vector<int> ops{1,1,2,2,3,3,4,5,5,5,6,6,6,6,6,6,7,7,8};
    for(int i=0;i<40000;i++){
        if(i%500==0)cmd(9);
        int op=ops[gen()%ops.size()];
        int arg=op==3?int(gen()%160)-5:int(gen()%30)-2;
        cmd(op,arg);
    }
    cout<<countTests<<" transitions checked successfully.\n";
}
