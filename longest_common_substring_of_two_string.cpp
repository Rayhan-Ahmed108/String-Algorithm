#include<bits/stdc++.h>
using namespace std;
string s1, s2;
const int N = 1e5 + 9;
const int p1 = 137, mod1 = 127657753, p2 = 277, mod2 = 987654319;

int n;
int power(long long n, long long k, int mod) {
  int ans = 1 % mod; n %= mod; if (n < 0) n += mod;
  while (k) {
    if (k & 1) ans = (long long) ans * n % mod;
    n = (long long) n * n % mod;
    k >>= 1;
  }
  return ans;
}

int ip1, ip2;
pair<int, int> pw[N], ipw[N];
void prec() {
  pw[0] =  {1, 1};
  for (int i = 1; i < N; i++) {
    pw[i].first = 1LL * pw[i - 1].first * p1 % mod1;
    pw[i].second = 1LL * pw[i - 1].second * p2 % mod2;
  }
  ip1 = power(p1, mod1 - 2, mod1);
  ip2 = power(p2, mod2 - 2, mod2);
  ipw[0] =  {1, 1};
  for (int i = 1; i < N; i++) {
    ipw[i].first = 1LL * ipw[i - 1].first * ip1 % mod1;
    ipw[i].second = 1LL * ipw[i - 1].second * ip2 % mod2;
  }
}

pair<int, int> string_hash(string s) {
  int n = s.size();
  pair<int, int> hs({0, 0});
  for (int i = 0; i < n; i++) {
    hs.first += 1LL * s[i] * pw[i].first % mod1;
    hs.first %= mod1;
    hs.second += 1LL * s[i] * pw[i].second % mod2;
    hs.second %= mod2;
  }
  return hs;
}
pair<int, int> pref[N];
void build1(string s) {
  int n = s.size();
  for (int i = 0; i < n; i++) {
    pref[i].first = 1LL * s[i] * pw[i].first % mod1;
    if (i) pref[i].first = (pref[i].first + pref[i - 1].first) % mod1;
    pref[i].second = 1LL * s[i] * pw[i].second % mod2;
    if (i) pref[i].second = (pref[i].second + pref[i - 1].second) % mod2;
  }
}
pair<int, int> pref1[N];
void build2(string s) {
  int n = s.size();
  for (int i = 0; i < n; i++) {
    pref1[i].first = 1LL * s[i] * pw[i].first % mod1;
    if (i) pref1[i].first = (pref1[i].first + pref1[i - 1].first) % mod1;
    pref1[i].second = 1LL * s[i] * pw[i].second % mod2;
    if (i) pref1[i].second = (pref1[i].second + pref1[i - 1].second) % mod2;
  }
}

pair<int, int> get_hash(int i, int j) {
  assert(i <= j);
  pair<int, int> hs({0, 0});
  hs.first = pref[j].first;
  if (i) hs.first = (hs.first - pref[i - 1].first + mod1) % mod1;
  hs.first = 1LL * hs.first * ipw[i].first % mod1;
  hs.second = pref[j].second;
  if (i) hs.second = (hs.second - pref[i - 1].second + mod2) % mod2;
  hs.second = 1LL * hs.second * ipw[i].second % mod2;
  return hs;
}

pair<int, int> get_hash1(int i, int j) {
  assert(i <= j);
  pair<int, int> hs({0, 0});
  hs.first = pref1[j].first;
  if (i) hs.first = (hs.first - pref1[i - 1].first + mod1) % mod1;
  hs.first = 1LL * hs.first * ipw[i].first % mod1;
  hs.second = pref1[j].second;
  if (i) hs.second = (hs.second - pref1[i - 1].second + mod2) % mod2;
  hs.second = 1LL * hs.second * ipw[i].second % mod2;
  return hs;
}

int rec(int len) {
    map<pair<int, int>, int> pr1;
    for(int i = 0; i + len - 1 < n; i++) {
        pr1[get_hash(i, i + len - 1)]++;
    }
    for(int i = 0; i + len - 1 < n; i++) {
        auto it = get_hash1(i, i + len - 1);
        if(pr1[it]) {
            return i;
        }
    }
    return -1;
}

int main() {
    prec();
    cin >> n;
    cin >> s1 >> s2;
    build1(s1);
    build2(s2);
    int lo = 1, hi = n, ans = -1, sum1 = -1;
    while(lo <= hi) {
        int mid = (lo + hi)/2;
        int sum = rec(mid);
        if(sum != -1) {
            ans = mid;
            sum1 = sum;
            lo = mid+1;
        }
        else hi = mid-1;
    }
    for(int i = sum1; i < sum1 + ans; i++) {
        cout << s2[i];
    }
    
}