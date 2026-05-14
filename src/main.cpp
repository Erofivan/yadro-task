#include <bits/stdc++.h>
using namespace std;
using ll = long long;

enum EventType { FINISH = 0, START = 1, WAIT = 2, READY = 3 };

struct Event {
    ll t;
    int type;
    long long seq;
    int k;
    int i;
    int j;
    int p;
    Event(ll t_, int type_, long long seq_, int k_, int i_, int j_, int p_ = 0)
        : t(t_), type(type_), seq(seq_), k(k_), i(i_), j(j_), p(p_) {}
};

struct Cmp {
    bool operator()(Event const& a, Event const& b) const {
        if (a.t != b.t) return a.t > b.t;
        if (a.type != b.type) return a.type > b.type;
        return a.seq > b.seq;
    }
};

int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc < 2) {
        cerr << "No input file provided\n";
        return 0;
    }
    ifstream in(argv[1]);
    if (!in.is_open()){
        cerr << "" << "\n";
        return 0;
    }
    vector<string> lines;
    string line;
    while (std::getline(in, line)) lines.push_back(line);
    auto fail_line = [&](int idx){
        if (idx < 0 || idx >= (int)lines.size()) cout << "" << '\n';
        else cout << lines[idx] << '\n';
        exit(0);
    };

    int idx = 0;
    if (idx >= (int)lines.size()) fail_line(idx);
    {
        stringstream ss(lines[idx]);
        long long Mll, Nll;
        if (!(ss >> Mll >> Nll)) fail_line(idx);
        if (Mll < 1 || Nll < 1) fail_line(idx);
        int M = (int)Mll;
        int N = (int)Nll;
        idx++;

        vector<vector<ll>> T;
        T.assign(max(0, M-1), vector<ll>(N,0));

        for (int i = 0; i < M-1; ++i){
            if (idx >= (int)lines.size()) fail_line(idx);
            stringstream ss2(lines[idx]);
            for (int j = 0; j < N; ++j){
                ll v;
                if (!(ss2 >> v)) fail_line(idx);
                if (v < 0) fail_line(idx);
                T[i][j] = v;
            }
                long long extra;
                if (ss2 >> extra) fail_line(idx);
            idx++;
        }
            vector<deque<int>> queues(N);
            vector<int> item_type;
            int S = 0;
        for (int j = 0; j < N; ++j){
            if (idx >= (int)lines.size()) fail_line(idx);
            stringstream ss3(lines[idx]);
            long long qjll;
            if (!(ss3 >> qjll)) fail_line(idx);
            if (qjll < 0) fail_line(idx);
            int qj = (int)qjll;
            for (int p = 0; p < qj; ++p){
                long long typell;
                if (!(ss3 >> typell)) fail_line(idx);
                int type = (int)typell;
                    if (type < 0 || type > max(0, M-2)) fail_line(idx);
                    queues[j].push_back(S);
                    item_type.push_back(type);
                    S++;
            }
                long long extra;
                if (ss3 >> extra) fail_line(idx);
            idx++;
        }
            struct Machine { deque<int> q; bool busy=false; int cur_k=-1; int cur_i=-1; ll finish_time=0; };
            vector<Machine> machines(N);
            for (int j = 0; j < N; ++j) machines[j].q = queues[j];

            priority_queue<Event, vector<Event>, Cmp> pq;
            long long seq = 0;
            auto push_event = [&](Event e){ e.seq = seq++; pq.push(e); };

            for (int j = 0; j < N; ++j){
                if (!machines[j].q.empty()){
                    int k = machines[j].q.front(); machines[j].q.pop_front();
                    int iop = item_type[k];
                    push_event(Event(0, START, 0, k, iop, j));
                }
            }

            int ready_cnt = 0;
            while (!pq.empty()){
                Event ev = pq.top(); pq.pop();
                ll tcur = ev.t;
                if (ev.type == START){
                    cout << "start " << tcur << " " << ev.k << " " << ev.i << " " << ev.j << '\n';
                    machines[ev.j].busy = true;
                    machines[ev.j].cur_k = ev.k;
                    machines[ev.j].cur_i = ev.i;
                    ll dur = 0;
                    if (ev.i >= 0) dur = T[ev.i][ev.j];
                    machines[ev.j].finish_time = tcur + dur;
                    push_event(Event(tcur + dur, FINISH, 0, ev.k, ev.i, ev.j));
                } else if (ev.type == FINISH){
                    cout << "finish " << tcur << " " << ev.k << " " << ev.i << " " << ev.j << '\n';
                    if (machines[ev.j].cur_k == ev.k) {
                        machines[ev.j].busy = false;
                        machines[ev.j].cur_k = -1;
                        machines[ev.j].cur_i = -1;
                    }

                    if (!machines[ev.j].q.empty()){
                        int nextk = machines[ev.j].q.front(); machines[ev.j].q.pop_front();
                        int nexti = item_type[nextk];
                        push_event(Event(tcur, START, 0, nextk, nexti, ev.j));
                    }

                    if (ev.i == (int)T.size()-1){
                        push_event(Event(tcur, READY, 0, ev.k, ev.i+1, ev.j));
                    } else {
                        item_type[ev.k] = ev.i + 1;
                        int newi = ev.i + 1;
                        ll best_val = LLONG_MAX; int best_j = 0;
                        for (int m = 0; m < N; ++m){
                            ll sum = 0;
                            for (int id : machines[m].q){
                                int tp = item_type[id];
                                sum += T[tp][m];
                            }
                            if (sum < best_val){ best_val = sum; best_j = m; }
                        }
                        if (!machines[best_j].busy && machines[best_j].q.empty()){
                            push_event(Event(tcur, START, 0, ev.k, newi, best_j));
                        } else {
                            int p = (int)machines[best_j].q.size();
                            machines[best_j].q.push_back(ev.k);
                            push_event(Event(tcur, WAIT, 0, ev.k, newi, best_j, p));
                        }
                    }

                } else if (ev.type == WAIT){
                    cout << "wait " << ev.t << " " << ev.k << " " << ev.i << " " << ev.j << " " << ev.p << '\n';
                } else if (ev.type == READY){
                    cout << "ready " << ev.t << " " << ev.k << " " << ev.j << '\n';
                    ready_cnt++;
                    if (ready_cnt == S){
                        cout << "stop " << ev.t << '\n';
                        return 0;
                    }
                }
            }

            if (S == 0) cout << "stop 0\n";
    }
    return 0;
}
