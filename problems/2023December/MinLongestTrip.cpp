#include<bits/stdc++.h>

using namespace std;

// Notes:
// Am reading the problem and am just blanking
// there are n towns
// there are m roads
// each road goes from a town a to town b and has a label l
// A trip of length k is defined at starting at a town x and going until k towns have been reached
// such that there exists a road between town x to x+1
// they guarantee no infinite length trips and no roads to the same pair of towns (does this matter?) (yes it does it says its one way)
// for trips of the same legngth they want
//            "Lexicographically minimumm sequence of road labels" (whatever that means)
// essentially just sort and find the least this makes sense actually
//
// 
//
//
// Things of note:
// "No infinite lenght trips" + "one way roads" -> Directed acyclic graphs
// 
//
// Initial Ideas:
//  Finding longest path seems rather simple?
//  DP + your favorite traversal should just do the trick?
//  I might be missing something so I will implement this for now and come back to it later
//  nvm i forgot the problem required you to care about the label
//  okay getting the max paths should be easy (sample 1)
//  but obtaining the minimum of those is less so
//
// Idea for getting the min len

const int MAXN = 2e5+5;

vector<pair<int,int>> adj[MAXN];

vector<int> rev[MAXN];
vector<int> layer[MAXN];


int outdeg[MAXN];
int dp[MAXN];
int rnk[MAXN];
long long sum[MAXN];

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);

  int n,m; cin >> n >> m;
  
  for (int i = 0; i < m; i++) {
    int a,b,l; cin >> a >> b >> l;
    adj[a].push_back({b,l});
    rev[b].push_back(a);
    outdeg[a]++;
  }
  

  // part 1: get the longest path(s)
  queue<int> q;

  for (int i = 1; i <= n; i++) {
    if (outdeg[i] == 0) {
      q.push(i);
    }
  }

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (int v: rev[u]) {
      dp[v] = max(dp[v], dp[u]+1);

      outdeg[v]--;

      if (outdeg[v] == 0) {
        q.push(v);
      }
    }
  }

  // part 2: get the labels 

  for (int i = 1; i <= n; i++) {
    layer[dp[i]].push_back(i);

    //cout << dp[i] << '\n';
  }

  for (int k = 1; k < n; k++) {
    vector<pair<pair<int,int>,int>> order;
    for (int u: layer[k]) {
      pair<int,int> best = {INT_MAX, INT_MAX};

      for ( auto [v, w] : adj[u]) {
        if (dp[v] != dp[u] - 1) continue;

        pair<int,int> candidate = {w, rnk[v]};
        if (candidate < best) {
          best = candidate;
          sum[u] = w + sum[v];
        }
      }

      order.push_back({best,u});
    }
  

    sort(order.begin(), order.end());

    int rnkVal = 0;
    for (int i = 0; i < order.size(); i++) {
      if (i > 0 && order[i].first != order[i-1].first) {
        rnkVal++;
      }
      int u = order[i].second;
      rnk[u] = rnkVal;
    }
  }
  for (int i =1; i <= n; i++) {
    cout << dp[i] << " " << sum[i] << '\n';
  }


}
