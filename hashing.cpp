#include<bits/stdc++.h>
using namespace std;
int base1 = 137, base2 = 277;
const int N = 1e5+9;
const int mod1 = 1e9 + 7, mod2 = 1e9+9;
int pw1[N], pw2[N];

//calculate pow(base, 0), pow(base, 1), pow(base, 2).........
void pre() {
pw1[0] = 1;
for(int i = 1; i < N; i++) {
    pw1[i] = 1LL * pw1[i-1] * base1 % mod1;
}
pw2[0] = 1;
for(int i = 1; i < N; i++) {
    pw2[i] = 1LL * pw2[i-1] * base2 % mod2;
}
}
pair<int, int> get_hash(string s) {
    int n = s.size(), ans = 0;
    for(int i = 0; i < n; i++) {
        ans += (1LL * pw1[i] * s[i]) % mod1;
        ans %= mod1;
    }
    int ans1 = 0;
    for(int i = 0; i < n; i++) {
        ans1 += (1LL * pw2[i] * s[i]) % mod2;
        ans1 %= mod2;
    }
    return {ans, ans1};
}
int main() {
    pre();
    int n;
    cin >> n;
   set<pair<int, int>>pr;
    while(n--) {
        string s;
        cin >> s;
        auto it = get_hash(s);
        pr.insert({it.first, it.second});
    }
    int q;
    cin >> q;
    while(q--) {
        string s;
        cin >> s;
        auto it = get_hash(s);
        if(pr.find(it) != pr.end()) {
            cout << "YES" << endl;
        }
        else {
            cout << "NO" << endl;
        }
    }
}