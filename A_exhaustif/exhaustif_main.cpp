#include "exhaustif_dfs_bfs.h"
#include "exhaustif_budget.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <filesystem>
#include <set>
#include <map>
#include <algorithm>
using namespace std;
namespace fs=std::filesystem;
using Solver=decltype(&recursiveDFS);
Solver methods[]={recursiveDFS,iterativeDFS,iterativeBFS};
string names[]={"DFS_rec","DFS_iter","BFS"};
const string header="id,family,n,capacity,algorithm,trial,status,elapsed_ms,value,weight,items,limit_ms,peak_states,estimated_bytes";
void check(const Instance& x,const Solution& s){
    double w=0,v=0;
    set<int> indices;
    for(int i:s.selectedItems){
        if(!indices.insert(i).second) throw runtime_error("Objet duplique");
        w+=x.items.at(i).poids;v+=x.items.at(i).valeur;
    }
    if(w>x.capacite||v!=s.maxValue||w!=s.totalWeight) throw runtime_error("Solution invalide");
}
int main(int argc,char** argv)try{
    if(argc<2) throw runtime_error("campagne dossier_dataset [ms] [taille facultative]");
    int ms=argc>2?stoi(argv[2]):1;
    if(ms<=0)throw runtime_error("Delai positif requis");
    string dir="resultats_"+to_string(ms)+"ms/";
    fs::create_directories(dir);
    vector<int> sizes={50,75,100,150,250,400,650,1000,1600,2500,4000,10000,10,20,30};
    if(argc>3)sizes={stoi(argv[3])};
    for(int n:sizes){
        string file=dir+"n"+to_string(n)+".csv",tmp=file+".tmp";
        cout<<"Chargement n = "<<n<<endl;
        vector<Instance> data;string error;
        if(!chargerDossier(argv[1],n,data,error))throw runtime_error(error);
        if(data.size()!=1000)throw runtime_error("Nombre d'instances inattendu");
        set<string> ids;
        for(auto& x:data)if(!ids.insert(x.id).second||x.n!=n||int(x.items.size())!=n)throw runtime_error("Donnees invalides");
        // Reprise : ne conserver que les blocs complets de neuf essais.
        map<string,map<string,string>> old;
        ifstream in(file);string line;
        if(in){
            if(getline(in,line)&&line!=header)throw runtime_error("Entete inattendu");
            while(getline(in,line)){
                if(in.eof()) break;
                stringstream ss(line);string c[12];bool ok=true;
                for(auto& f:c)if(!getline(ss,f,','))ok=false;
                if(ok&&ids.count(c[0])&&c[2]==to_string(n)&&c[11]==to_string(ms))
                    old[c[0]][c[4]+c[5]]=line;
            }
        }
        in.close();
        ofstream clean(tmp);clean<<header<<'\n';
        set<string> done;
        for(auto& x:data){
            auto& block=old[x.id];bool ok=true;
            for(auto name:names)for(int t=1;t<=3;t++)if(!block.count(name+to_string(t)))ok=false;
            if(ok){done.insert(x.id);for(auto& entry:block)clean<<entry.second<<'\n';}
        }
        clean.close();if(!clean)throw runtime_error("Ecriture impossible");
        fs::rename(tmp,file);
        ofstream out(file,ios::app);out<<fixed<<setprecision(6);
        for(auto& x:data){
            if(done.count(x.id))continue;
            double best=-1;
            for(int t=0;t<3;t++)for(int j=0;j<3;j++){
                int k=(j+t)%3;
                string status="OK";Solution s{};
                peakBytes=peakStates=0; Budget b(ms,256ULL*1024*1024);active=&b;
                try{s=methods[k](x.items,x.capacite);}
                catch(Stop e){status=e.reason;}
                catch(const bad_alloc&){status="ALLOC_FAILED";}
                double dt=b.elapsed();active=nullptr;
                if(status=="OK"&&dt>ms)status="TIMEOUT";
                if(status=="OK"){
                    check(x,s);
                    if(best>=0&&best!=s.maxValue)throw runtime_error("Valeurs divergentes "+x.id);
                    best=s.maxValue;
                }
                out<<x.id<<','<<x.famille<<','<<n<<','<<x.capacite<<','<<names[k]<<','<<t+1<<','<<status<<','<<dt<<',';
                if(status=="OK"){
                    out<<s.maxValue<<','<<s.totalWeight<<',';
                    for(int i:s.selectedItems)out<<x.items[i].index<<' ';
                }else out<<",,";
                out<<','<<ms<<','<<peakStates<<','<<peakBytes<<'\n';
            }
            out.flush();if(!out)throw runtime_error("Erreur CSV");
            done.insert(x.id);
            if(done.size()%25==0)cout<<"n = "<<n<<" : "<<done.size()<<"/1000"<<endl;
        }
        cout<<"n = "<<n<<" termine : 9000 essais"<<endl;
    }
    cout<<"Termine : "<<dir<<endl;
}catch(const exception& e){cerr<<e.what()<<endl;return 1;}
