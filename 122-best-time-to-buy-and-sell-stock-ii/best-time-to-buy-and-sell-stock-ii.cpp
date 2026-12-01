class Solution {
public:

    int solve(int index, int buy, vector<int>& prices){

        if(index == prices.size()){
            return 0;
        }

        int profit= 0;
        if(buy){
            profit= max( (-prices[index] + solve(index + 1, 0, prices)) , (0 + solve(index + 1, 1, prices)) );
        }
        else{
            profit= max( (+prices[index] + solve(index + 1, 1, prices)) , (0 + solve(index + 1, 0, prices)) );
        }

        return profit;

    }
    
    int solveMem(int index, int buy, vector<int>& prices, vector<vector<int>> &dp){

        if(index == prices.size()){
            return 0;
        }

        if(dp[index][buy] != -1){
           return dp[index][buy]; 
        }


        int profit= 0;
        if(buy){
            profit= max( (-prices[index] + solveMem(index + 1, 0, prices, dp)) , (0 + solveMem(index + 1, 1, prices, dp)) );
        }
        else{
            profit= max( (+prices[index] + solveMem(index + 1, 1, prices, dp)) , (0 + solveMem(index + 1, 0, prices, dp)) );
        }

        return dp[index][buy]= profit;

    }

    

    int maxProfit(vector<int>& prices) {
        
        //return solve(0, 1, prices);

        int n= prices.size();
        vector<vector<int>> dp(n, vector<int> (2, -1));
        return solveMem(0, 1, prices, dp);


    }
};