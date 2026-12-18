#include "exhaustif_budget.h"
#include "exhaustif_dfs_bfs.h"
#include <functional>
#include <stack>
#include <queue>
#include <stdexcept>
#include <utility>
using namespace std;

Solution recursiveDFS(const vector<Item>& items, double capacity) {
    if (capacity < 0) throw invalid_argument("Capacite invalide");
    Solution best = {0, 0, {}};
    vector<int> currentItems;
    function<void(int,double,double)> dfs =
    [&](int i, double currentWeight, double currentValue) {
        tick();
        auto addr=reinterpret_cast<uintptr_t>(&i);
        if(!i)baseAddr=addr;
        recordPeak(i+1,(addr>baseAddr?addr-baseAddr:baseAddr-addr)+sizeof(i)+2*sizeof(double)+4*(currentItems.capacity()+best.selectedItems.capacity()));
        if (i == (int)items.size()) {
            if (currentValue > best.maxValue)
                best = {currentValue, currentWeight, currentItems};
            return;
        }
        if (currentWeight + items[i].poids <= capacity) {
            currentItems.push_back(i);
            dfs(i+1, currentWeight+items[i].poids, currentValue+items[i].valeur);
            currentItems.pop_back(); // retour arriere
        }
        dfs(i+1, currentWeight, currentValue);
    };
    dfs(0,0,0);
    return best;
}

Solution iterativeDFS(const vector<Item>& items, double capacity) {
    if (capacity < 0) throw invalid_argument("Capacite invalide");
    Solution best = {0,0,{}};
    vector<int> currentItems;
    struct Frame {
        int i;
        double weight, value;
        int stage;
        bool added; // le parent a pris un objet pour arriver ici
    };
    stack<Frame> st;
    st.push({0,0,0,0,false});
    while (!st.empty()) {
        tick();
        recordPeak(st.size(),st.size()*sizeof(Frame)+4*(currentItems.capacity()+best.selectedItems.capacity()));
        Frame& f = st.top();
        if (f.i == (int)items.size()) {
            if (f.value > best.maxValue)
                best = {f.value, f.weight, currentItems};
        } else if (f.stage == 0) {
            f.stage = 1;
            const Item& item = items[f.i];
            if (f.weight + item.poids <= capacity) {
                currentItems.push_back(f.i);
                st.push({f.i+1,f.weight+item.poids,f.value+item.valeur,0,true});
            }
            continue;
        } else if (f.stage == 1) {
            f.stage = 2;
            st.push({f.i+1,f.weight,f.value,0,false});
            continue;
        }
        // Feuille ou deux branches terminees
        if (f.added) currentItems.pop_back();
        st.pop();
    }
    return best;
}

Solution iterativeBFS(const vector<Item>& items, double capacity) {
    if (capacity < 0) throw invalid_argument("Capacite invalide");
    Solution best = {0,0,{}};
    struct State {
        int i;
        double weight, value;
        vector<int> selected;
    };
    queue<State> q;
    size_t bytes = 0;
    auto cost = [](const State& s){ return sizeof(State)+s.selected.capacity()*sizeof(int); };
    auto enqueue = [&](State& s){
        bytes += cost(s);
        if (active && active->bytes && bytes > active->bytes) throw Stop{"QUEUE_LIMIT"};
        q.push(std::move(s));
        recordPeak(q.size(),bytes+4*best.selectedItems.capacity());
    };
    State initial{0,0,0,{}}; enqueue(initial);
    while (!q.empty()) {
        tick();
        bytes -= cost(q.front());
        State current = std::move(q.front());
        q.pop();
        if (current.i == (int)items.size()) {
            if (current.value > best.maxValue)
                best = {current.value,current.weight,std::move(current.selected)};
            continue;
        }
        int i = current.i;
        if (current.weight + items[i].poids <= capacity) {
            State take = current;
            take.i++;
            take.weight += items[i].poids;
            take.value += items[i].valeur;
            take.selected.push_back(i);
            enqueue(take);
        }
        // Reutiliser current pour la branche sans l'objet
        current.i++;
        enqueue(current);
    }
    return best;
}
