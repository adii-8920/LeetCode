class Solution {
public:

    int solve(vector<int>& cost, int n){

        if(n == 0){
            return cost[0];
        }
        if(n == 1){
            return cost[1];
        }

        int ans= cost[n] + min(solve(cost, n-1) , solve(cost, n-2));

        return ans;

    }
    int solveMem(vector<int>& cost, int n, vector<int> &dp){

        if(n == 0){
            return cost[0];
        }
        if(n == 1){
            return cost[1];
        }
        if(dp[n] != -1){
            return dp[n];
        }

        dp[n]= cost[n] + min(solveMem(cost, n-1, dp) , solveMem(cost, n-2,dp));

        return dp[n];

    }  

    int solveTab(vector<int>& cost, int n){

        vector<int> dp(n+1, 0);

        dp[0]= cost[0];
        dp[1]= cost[1];

        for(int i= 2; i< n; i++){
            dp[i]= cost[i] + min(dp[i-1] , dp[i-2]);
        }

        dp[n] = min(dp[n-1] , dp[n-2]);
        return dp[n];


        /*
        Basically isme loop hum wo last stair se pehle ke liye chala rahe hain (`< n` tak) and then last stair ka answer hum generate kar rahe hain, minimum leke, aur usko return kar rahe hain?? very very shrot erpely
        */
    }

    int solveSpace(vector<int>& cost, int n){

        int prev1= cost[1];
        int prev2= cost[0];
        

        for(int i= 2; i< n; i++){
            int curr= cost[i] + min(prev1 , prev2);
            prev2= prev1;
            prev1= curr;
        }

        int ans = min(prev1 , prev2);
        return ans;
    }



    int minCostClimbingStairs(vector<int>& cost) {
        
        int n= cost.size();

        //int ans= min(solve(cost, n-1) , solve(cost, n-2));

        //vector<int> dp(n+1, -1);
        //int ans= min(solveMem(cost, n-1, dp) , solveMem(cost, n-2, dp));


        //return solveTab(cost, n);

        return solveSpace(cost, n);


    }
};