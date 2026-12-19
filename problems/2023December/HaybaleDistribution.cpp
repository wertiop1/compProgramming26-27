#include<bits/stdc++.h>

using namespace std;

void solve(int n, const vector<int> &x,const vector<long long>& preX) {// int minx, int maxx) {
  int a,b;
  cin >> a >> b;

  // first idea:
  // Just bash through all values y from min(x) to max(x);
  // O(q*n^2) not really but same worst case 
  // worst case: (2*10^5)^3
  // will TLE immediately
  // from impl -> grading server TLEs on tc3
  // when N,Q <= 500
  //
  // Another note on this idea that i realized afterwards 
  // was that technically you only have to test each x value
  // since theres no difference between shifting y one value
  // to the left since the haybales wasted would be the same
  // Assuming of course that that shift doesnt move it to a different side of an x valeu?
  //
  // no scratch all of that a and b actually matter here
  // so essentially what you do have to iterate through all of x
  // + this doesnt actually reduce the time complexity worst case
  //
  // so after deriving H(Y) it turns out that this was the right idea and that you only have to test actual values of x
  // well not right, but it can get to tc 6 without further optimization (although this may be due to bad testcases)
  //
/*
 int ans = 2147483647;
  int haybalesWasted;
  for (int i = minx; i <= maxx; i++) {
    haybalesWasted = 0;
    for (auto &xVal : x) {
      if (xVal < i) haybalesWasted += a * (i-xVal);
      else haybalesWasted += b * (xVal - i);
    }
    ans = min(ans, haybalesWasted);
  }
  cout << ans << endl; 
*/
  // second idea:
  // can we shorten q*n^2 to q*n (again not really but same worst case)
  // essentially drop iterating through x every time
  // I think the idea here would be to realize that 
  // we can calculate the haybales wasted from the 
  // rightmost/leftmost (doesnt matter just be consistent) value
  // and essentially iterating left just changes something to a b value if it crosses that x value
  // therefore theoritically there is an O(1) method for getting the haybalesWasted given the Y value
  // adding onto that idea theres probably some method to avoid iterating for every Y value
  // essentially allowing  this solve function to just be O(1) total 
  // but it is possibly more useful to attempt to just solve for this O(1) haybalesWasted solution first 
  //
  // so after a bit of thinking
  // I am apparently quite washed
  // and did not instantly clock the prefix sum (????)
  //
  // The idea essentially becomes we get prefix sum array (preX) 
  // where preX[i] is the sum of the first i elements of sorted array x 
  // and given k barns that are to the left of y
  //  the summation of the left positions are prXe[k]
  //  and the summation of the rightpositions are preX[n] - preX[k]
  //  so essentially haybalesWasted, a function we'll call H.
  //  H(y) = a(k*y - preX[k]) + b((n-k)*y - preX[n] + preX[k])
  // solved for the above wrong rightside signs are incorrect so we get:
  // H(y) = a(k*y - preX[k]) - b((n-k)*y - preX[n] + preX[k])
  //
  // after adding the idea from earlier since it appears that the x values in between dont matter
  // Time complexity is O(Q*N)
  // worst case: (2*10^5)^2 or 4*10^10
  // passes TC 1-6
  //
  
  /*
  long long ans = LLONG_MAX; //possibly useful macros (maybe learning the cpp language would be a good idea)
  long long haybalesWasted; //theoritically both of these cross longlongs but who cares

  vector<long long> preX(n+1);
  preX[0] = 0;
  for (int i = 0; i < n; i++) {
    preX[i+1] = preX[i] + x[i];
  }
  int left = 0; 
  //for (long long y = minx; y <= maxx; y++) {
  for (long long y : x) { // lowk would like the grader to say if int overflow occured post contest 
    while (left < n && y >= x[left]) { // biggest dumbass in the universe
      left++;
    }

    haybalesWasted = a * (left * y -preX[left]) - b* ((n-left) * y - preX[n] + preX[left]);
    ans = min(ans, haybalesWasted);
  }
  cout << ans << endl;*/
  // Third Idea:
  // Straight math
  //
  // assuming k is constant (its not but whatever)
  // H(y+1) - H(y) = a*k - b*(n-k)
  //
  // also notabely until you increment past an x value which should be accounted for this k being constant doesnt matter
  // 
  // essentially every increment of x should be increasing H by some constant value 
  // said constant value can also be negative
  //
  // Since we want to find the minima of this H function
  // we can denote that its like a sorta quadratic 
  // and that its derivative -ish (see above) is effectively either strictly positive or negative
  // so effectively the extrema will be located where the derivative is 0
  // ak - bn + bk = 0
  // (a+b)k -bn =0
  // k = bn/(a+b)
  //
  // ^ is not guaranteed to be an integer
  // either the floor or the ceiling
  // well technically it should just be the first value? or do we test both?
  //
  // its the first value always although a comparison in contest would possibly be better since its no effective time loss

  
  long long left = (1LL*b*n + a+b-1) / (a+b);//ceil((b*n) / (a+b));
  long long y = x[left-1];
  cout << a*(left*y - preX[left]) - b*((n - left) * y - preX[n] + preX[left]) << endl;
  

 


}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(0);
  int n; cin >> n;
  vector<int> x(n);
  for (auto &i : x) { cin >> i; }
  int q; cin >> q;

  //auto [min_it, max_it] = minmax_element(x.begin(),x.end());
  
  sort(x.begin(), x.end());
  //int minx = x[0], maxx = x[n-1];//minx = *min_it, maxx = *max_it;

  vector<long long> preX(n+1);
  preX[0] = 0;
  for (int i = 0; i < n; i++) {
    preX[i+1] = preX[i] + x[i];
  }

  while (q--) { 
    solve(n,x, preX);
  }
}
