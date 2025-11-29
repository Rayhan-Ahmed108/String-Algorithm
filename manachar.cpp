// ALLAH IS ALMIGHTY
// NEVER GIVE UP JEYAM
// TRY TRY & TRY

#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> len;
vector<int> manachar(string s) {
    string t = "@"; 
    for (auto c : s) {
        t += "#";
        t += c;
    }
    t += "#$"; 

    int n = t.size();
    len.assign(n, 0); 

    int l = 0, r = 0;
    for (int i = 1; i < n - 1; i++) {
        int mirror = 2 * l - i;
        if (i < r)
            len[i] = min(r - i, len[mirror]);

        while (t[i + len[i] + 1] == t[i - len[i] - 1])
            len[i]++;

        if (i + len[i] > r) {
            l = i;
            r = i + len[i];
        }
    }
    return len;
}

int32_t main() {
    string s;
    cin >> s;
    int n = s.size();
    vector<int> len = manachar(s);
    int mx = 0, center = 0;
    for (int i = 1; i < len.size() - 1; i++) {
        if (len[i] > mx) {
            mx = len[i];
            center = i;
        }
    }

    // int start = (center - mx) / 2;
    // string ans = s.substr(start, mx);
    // cout << "Longest Palindromic Substring: " << ans << '\n';
    for (int i = 0; i < n; i++) {
        int pos = 2 * i + 2;
        cout << len[pos] << ' ';
    }
}
