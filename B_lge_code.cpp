#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define maxn 105
#define maxval 1e9

const ll mod = 1e9 + 7;

ll power(ll n){
    ll ans = 1;
    for(ll i = 1;i <= n;++i){
        ans *= i;
        ans %= mod;
    }
    return ans;
}

void solve(){
    ll n, m;
    cin >> n >> m;
    vector<ll> arr(n + 1);
    for(ll i = 1;i <= n;++i){
        cin >> arr[i];
    }
    sort(arr.begin(), arr.end());

    vector<ll> prefix(n + 1, 0);
    for(ll i = 0;i < m;++i){
        ll a, b;
        cin >> a >> b;
        prefix[a]++;
        if(b < n){
            prefix[b + 1]--;
        }
    }
    for(ll i = 2;i <= n;++i){
        prefix[i] += prefix[i - 1];
    }
    sort(prefix.begin(), prefix.end());

    ll ans = 0;
    for(ll i = 1;i <= n;++i){
        ans += arr[i] * prefix[i];
    }
    cout << ans << " ";

    ll ans2 = 1;
    for(ll i = 1;i <= n;++i){
        ll cnt = 1;
        for(ll j = i + 1;j <= n;++j){
            if(prefix[j] == prefix[i]){
                ++cnt;
            }else{
                break;
            }
        }
        //cout << cnt << " ";
        ans2 = (ans2 * power(cnt)) % mod;
        i += cnt - 1;
    }
    cout << ans2 << endl;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc;cin >> tc;while(tc--){solve();}
    return 0;
}