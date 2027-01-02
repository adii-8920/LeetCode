class Solution {
public:

    int solve(vector<int> &nums, int n){

        //base case
        if(n < 0){
            return 0;
        }
        if(n == 0){
            return nums[0];
        }

        int incl= nums[n] + solve(nums, n-2);
        int excl= 0 + solve(nums, n-1);

        return max(incl, excl);
    }

    int solveMem(vector<int> &nums, int n, vector<int> &dp){

        //base case
        if(n < 0){
            return 0;
        }
        if(n == 0){
            return nums[0];
        }
        if(dp[n] != -1){
            return dp[n];
        }

        int incl= nums[n] + solveMem(nums, n-2, dp);
        int excl= 0 + solveMem(nums, n-1, dp);

        return dp[n]= max(incl, excl);

}

    int rob(vector<int>& nums) {
        
        int n= nums.size();
        //return solve(nums, n-1);

        vector<int> dp(n+1, -1);
        return solveMem(nums, n-1, dp);
    }
};