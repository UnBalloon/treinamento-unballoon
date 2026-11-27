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
	string t, p; cin >> t >> p;
	string s = p + "#" + t;
	int n = s.size();
	vector<int> bordas(n+1);
	// calcular as bordas
	bordas[1] = 0;
	for(int i = 2; i <= n; i++){
		// segundo estado vivo mais a frente ate agora
		int atual = bordas[i-1];
		// vou colocar a letra s[i]
		while (atual > 0 and s[atual] != s[i-1]){
			atual = bordas[atual];
		}
		// estado vai avancar		
		if (s[atual] == s[i-1])bordas[i] = atual + 1;
		// recuamos ate chegar no 0, que nao avancou
		else bordas[i] = atual;
	}
	// bordas[0-p.size()] = padrao + #
	// bordas[p.size()+1] = texto
	int matchings = 0;
	for(int i = p.size()+1; i <= s.size(); i++){
		if (bordas[i] == p.size())matchings++;
	}
	cout << matchings << endl;
}