#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define maxn 105
#define maxval 1e9

char mat[3][3];
int visited[3][3];
string ans = "";
string tmp, temp;

int fin = 0;
int vis[9];
char binary[9];

void checkscore(int i, int j){
    int cnt = 0;
    if(i == 0 && j == 0){
        if(visited[0][1] == 1 && visited[0][2] == 1) ++cnt;
        if(visited[1][0] == 1 && visited[2][0] == 1) ++cnt;
        if(visited[1][1] == 1 && visited[2][2] == 1) ++cnt;
    }
    if(i == 0 && j == 1){
        if(visited[0][0] == 1 && visited[0][2] == 1) ++cnt;
        if(visited[1][1] == 1 && visited[2][1] == 1) ++cnt;
    }
    if(i == 0 && j == 2){
        if(visited[0][0] == 1 && visited[0][1] == 1) ++cnt;
        if(visited[1][2] == 1 && visited[2][2] == 1) ++cnt;
        if(visited[1][1] == 1 && visited[2][0] == 1) ++cnt;
    }
    if(i == 1 && j == 0){
        if(visited[0][0] == 1 && visited[2][0] == 1) ++cnt;
        if(visited[1][1] == 1 && visited[1][2] == 1) ++cnt;
    }
    if(i == 1 && j == 1){
        if(visited[0][0] == 1 && visited[2][2] == 1) ++cnt;
        if(visited[0][2] == 1 && visited[2][0] == 1) ++cnt;
        if(visited[0][1] == 1 && visited[2][1] == 1) ++cnt;
        if(visited[1][0] == 1 && visited[1][2] == 1) ++cnt;
    }
    if(i == 1 && j == 2){
        if(visited[0][2] == 1 && visited[2][2] == 1) ++cnt;
        if(visited[1][0] == 1 && visited[1][1] == 1) ++cnt;
    }
    if(i == 2 && j == 0){
        if(visited[0][0] == 1 && visited[1][0] == 1) ++cnt;
        if(visited[1][1] == 1 && visited[0][2] == 1) ++cnt;
        if(visited[2][1] == 1 && visited[2][2] == 1) ++cnt;
    }
    if(i == 2 && j == 1){
        if(visited[2][0] == 1 && visited[2][2] == 1) ++cnt;
        if(visited[0][1] == 1 && visited[1][1] == 1) ++cnt;
    }
    if(i == 2 && j == 2){
        if(visited[0][0] == 1 && visited[1][1] == 1) ++cnt;
        if(visited[0][2] == 1 && visited[1][2] == 1) ++cnt;
        if(visited[2][0] == 1 && visited[2][1] == 1) ++cnt;
    }
    ans += to_string(cnt);
}

void check(){
    ans = "";
    for(int i = 0;i < 3;++i){
        for(int j = 0;j < 3;++j){
            visited[i][j] = 0;
        }
    }

    for(int i = 0;i < 9;++i){
        for(int j = 0;j < 3;++j){
            int check = 0;
            for(int k = 0;k < 3;++k){
                if(mat[j][k] == binary[i]){
                    visited[j][k] = 1;
                    checkscore(j, k);
                    if(temp[i] != ans[i]){
                        return;
                    }
                    check = 1;
                    break;
                }
            }
            if(check == 1){
                break;
            }
        }
    }
    fin = 1;
    for(int i = 0;i < 9;++i){
        cout << binary[i];
    }
    cout << endl;
    return;
}

void back(int pos){
    if(fin == 1){
        return;
    }

    for(int i = 0;i < 9;++i){
        if(!vis[i]){
            binary[pos] = tmp[i];
            vis[i] = 1;
            if(pos == 8) check();
            else back(pos + 1);
            vis[i] = 0;
        }
    }
}

void solve(){
    memset(vis, 0, sizeof(vis));
    fin = 0;
    ans = "";
    string s;
    cin >> s;
    for(int i = 0;i < 3;++i){
        for(int j = 0;j < 3;++j){
            cin >> mat[i][j];
            visited[i][j] = 0;
        }
    }
    for(int i = 0;i < 9;++i){
        for(int j = 0;j < 3;++j){
            int check = 0;
            for(int k = 0;k < 3;++k){
                if(mat[j][k] == s[i]){
                    visited[j][k] = 1;
                    //cout << j << " " << k << endl;
                    checkscore(j, k);
                    check = 1;
                    break;
                }
            }
            if(check == 1){
                break;
            }
        }
    }
    cout << ans << " ";

    temp = ans;
    tmp = s;
    sort(tmp.begin(), tmp.end());
    back(0);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc;cin >> tc;while(tc--){solve();}
    return 0;
}