class Solution {
public:
    struct State {
       int And;
       int Gcd;
       int cnt; // number of subarrays which have & = And and gcd = Gcd
    };
    long long countSubarrays(vector<int>& nums) {

        long long total = 0;
        int n = nums.size();
        vector<State> prev;
      
        for(int x : nums){
            vector<State> curr;
            curr.push_back({x , x , 1}); // create [x]

            for(auto &s : prev){
                int a = s.And & x;
                int g = gcd(s.Gcd , x);
                int cnt = s.cnt; // if the prev index 'i' had x subarrays whose and were y and gcd was z ending at that 'i', we can now say upon adding this curr element into those subarrays , count of subarrays ending at curr index with and a and gcd g is prev.cnt or s.cnt.

                if(curr.back().And == a && curr.back().Gcd == g){
                    curr.back().cnt += cnt;
                }
                else{
                    curr.push_back({a , g , cnt});
                }
            }
             for(auto &s : curr) {
                if(s.And == s.Gcd) {
                    total += s.cnt;
                }
            }
            prev = curr;
            
        }

      
        return total;
    }
};