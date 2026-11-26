#include<bits/stdc++.h>
using namespace std;

#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

template<class S> struct KMP_NFA {
	int n; S p;
	vector<int> nb;
	KMP_NFA(const S & s) : n(sz(s)), p(s), nb(n+1) {
		for(int i = 1; i < n; i++)nb[i+1] = nxt(nb[i], p[i]);
	}
	template<class C> int nxt(int i, C c){
		while(i) {
			if (i < n and p[i] == c)return i+1;
			else i = nb[i];
		}
		return p[0] == c;
	}
};

struct KMP_DFA {
	int n; vector<int> nb;
	vector<array<int, 26>> dfa;
	KMP_DFA(string s): n(sz(s)), nb(n+1), dfa(n+1, array<int, 26>()) {
		s.push_back('#');
		for(int i = 0; i <= n; i++)for(int c = 0; c < 26; c++)
			if (s[i] == c)nb[i+1] = dfa[nb[i]][c], dfa[i][c] = i+1;
			else dfa[i][c] = dfa[nb[i]][c];
	}
};


int main(){
	cin.tie(0)->sync_with_stdio(0);
	string s, t; cin >> s >> t;
	for(char& c : s)if (c != '?')c -= 'a';
	for(char& c : t)c -= 'a';
	KMP_DFA kmp(t);
	int n = sz(s), m = sz(t);
	vector dp(n+1, vector(m+1, 0));
	for(int i = n-1; i >= 0; i--)for(int j = 0; j <= m; j++){
		if (s[i] == '?'){
			for(int c = 0; c < 26; c++){
				int nj = kmp.dfa[j][c];
				dp[i][j] = max(dp[i][j], (nj == m) + dp[i+1][nj]);
			}
		}
		else {
			int nj = kmp.dfa[j][s[i]]; 
			dp[i][j] = (nj == m) + dp[i+1][nj];
		}
	}
	cout << dp[0][0] << endl;
}