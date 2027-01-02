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

int solveTab(vector<int> &nums){

    int n= nums.size();
    vector<int> dp(n+1, 0);

    dp[0]= nums[0];

    for(int i= 1; i< n; i++){
        
        int incl= nums[i];

        if(i-2 >= 0)    
            incl+= dp[i-2];

        int excl= 0 + dp[i-1];

        dp[i]= max(incl, excl);
    }

    return dp[n-1];

}

int solveSpace(vector<int> &nums){

    int n= nums.size();
    int prev2= 0;
    int prev1= nums[0];

    for(int i= 1; i< n; i++){

        int incl= nums[i];

        if(i-2 >= 0)    
            incl+= prev2;
        int excl= 0 + prev1;

        int curr= max(incl, excl);

        prev2= prev1;
        prev1= curr;
    }

    return prev1;

}

    int rob(vector<int>& nums) {
        
        //int n= nums.size();
        //return solve(nums, n-1);

        //vector<int> dp(n+1, -1);
        //return solveMem(nums, n-1, dp);

        //return solveTab(nums);
        return solveSpace(nums);
    }
};