#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define maxn 105
#define maxval 1e9

int n;
int binary[16];
vector<pair<ll, pair<ll, ll>>> logs(16);
vector<pair<ll, pair<ll, ll>>> fin;
int endin = 0;

int check1(){
    for(int i = 1;i < n - 1;++i){
        if(i % 2 == 1){
            if(fin[i].second.second > fin[i - 1].second.second && fin[i].second.second > fin[i + 1].second.second){
                continue;
            }else{
                return 0;
            }
        }else{
            if(fin[i].second.second < fin[i - 1].second.second && fin[i].second.second < fin[i + 1].second.second){
                continue;
            }else{
                return 0;
            }
        }
    }
    return 1;
}

int check2(){
    for(int i = 1;i < n - 1;++i){
        if(i % 2 == 1){
            if(fin[i].second.second < fin[i - 1].second.second && fin[i].second.second < fin[i + 1].second.second){
                continue;
            }else{
                return 0;
            }
        }else{
            if(fin[i].second.second > fin[i - 1].second.second && fin[i].second.second > fin[i + 1].second.second){
                continue;
            }else{
                return 0;
            }
        }
    }
    return 1;
}

void check(){
    fin.clear();
    vector<pair<ll, pair<ll, ll>>> left;
    vector<pair<ll, pair<ll, ll>>> right;
    for(int i = 0;i < n - 1;++i){
        if(binary[i] == 0){
            left.push_back(logs[i]);
        }else{
            right.push_back(logs[i]);
        }
    }

    for(int i = 1;i < left.size();++i){
        if(left[i].second.first == left[i - 1].second.first){
            return;
        }
    }

    for(int i = 1;i < right.size();++i){
        if(right[i].second.first == right[i - 1].second.first){
            return;
        }
    }

    reverse(right.begin(), right.end());
    for(int i = 0;i < left.size();++i){
        fin.push_back(left[i]);
    }
    fin.push_back(logs[n - 1]);
    for(int i = 0;i < right.size();++i){
        fin.push_back(right[i]);
    }
    if(left.empty() || right.empty()){
        return;
    }
    if(check1() == 1 || check2() == 1){
        for(int i = 0;i < fin.size();++i){
            cout << fin[i].first << " ";
        }
        cout << endl;
        endin = 1;
        return;
    }
}

void back(int pos){
    if(endin == 1){
        return;
    }
    for(int i = 0;i <= 1;++i){
        binary[pos] = i;
        if(pos == n - 2) check();
        else back(pos + 1);
    }
}

int cmp(const pair<ll, pair<ll, ll>> &a, const pair<ll, pair<ll, ll>> &b){
    return a.second.first < b.second.first;
}

void solve(){
    endin = 0;
    cin >> n;
    for(int i = 0;i < n;++i){
        ll a;
        cin >> a;
        logs[i].second.first = a;
    }
    for(int i = 0;i < n;++i){
        ll b;
        cin >> b;
        logs[i].first = i + 1;
        logs[i].second.second = b;
    }
    sort(logs.begin(), logs.begin() + n, cmp);
    back(0);
    if(endin == 0){
        cout << -1 << endl;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc;cin >> tc;while(tc--){solve();}
    return 0;
}