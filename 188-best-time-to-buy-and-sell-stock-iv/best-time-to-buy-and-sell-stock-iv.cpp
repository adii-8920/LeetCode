class Solution {
public:

    //Using Part-3's Solution
    int solvePart3(vector<int> & prices, int k){
        
        int n=  prices.size();
        vector<vector<int>> curr(2, vector<int>(k+1, 0));
        vector<vector<int>> next(2, vector<int>(k+1, 0));

        for(int index= n-1; index>= 0; index--){
            for(int buy= 0; buy<= 1; buy++){
                for(int limit= 1; limit<= k; limit++){

                    int profit= 0;
                    if(buy){
                        profit= max( (-prices[index] + next[0][limit]) , (0 + next[1][limit]) );
                    }
                    else{
                        profit= max( (+prices[index] + next[1][limit-1]) , (0 + next[0][limit]) );
                    }

                    curr[buy][limit]= profit;
                }
            }
            next= curr;
        }

        return next[1][k];
    }

    int solve(int index, int operationNo, int k, vector<int> &prices){

        if(index == prices.size()){
            return 0;
        }
        
        if(operationNo == 2*k){
            return 0;
        }

        int profit= 0;

        if(operationNo % 2 == 0){
            //Buy is Allowed
            profit= max( (-prices[index] + solve(index + 1, operationNo+ 1, k, prices)) , (0 + solve(index + 1, operationNo, k, prices)) );
        }
        else{
            profit= max( (+prices[index] + solve(index + 1, operationNo+ 1, k, prices)) , (0 + solve(index + 1, operationNo, k, prices)) );
        }

        return profit;

    }

    int solveMem(int index, int operationNo, int k, vector<int> &prices, vector<vector<int>> &dp){

        if(index == prices.size()){
            return 0;
        }
        
        if(operationNo == 2*k){
            return 0;
        }

        if(dp[index][operationNo] != -1){
            return dp[index][operationNo];
        }

        int profit= 0;

        if(operationNo % 2 == 0){
            //Buy is Allowed
            profit= max( (-prices[index] + solveMem(index + 1, operationNo+ 1, k, prices, dp)) , (0 + solveMem(index + 1, operationNo, k, prices, dp)) );
        }
        else{
            profit= max( (+prices[index] + solveMem(index + 1, operationNo+ 1, k, prices, dp)) , (0 + solveMem(index + 1, operationNo, k, prices, dp)) );
        }

        return dp[index][operationNo]= profit;

    }

    int solveTab(int k, vector<int>& prices){

        int n= prices.size();
        vector<vector<int>> dp(n+1, vector<int>(2*k+1, 0));

        for(int index= n-1; index>= 0; index--){
            for(int operationNo= 2*k-1; operationNo>= 0; operationNo--){

                int profit= 0;

                if(operationNo % 2 == 0){
                    //Buy is Allowed
                    profit= max( (-prices[index] + dp[index + 1][operationNo+ 1]) , (0 + dp[index + 1][operationNo]) );
                }
                else{
                    profit= max( (+prices[index] + dp[index + 1][operationNo+ 1]) , (0 +dp[index + 1][operationNo]) );
                }

                dp[index][operationNo]= profit;
            }
        }

        return dp[0][0];

    }

    int solveSpace(int k, vector<int>& prices){

        int n= prices.size();
        vector<int> curr(2*k+1 , 0);
        vector<int> next(2*k+1 , 0);

        for(int index= n-1; index>= 0; index--){
            for(int operationNo= 2*k-1; operationNo>= 0; operationNo--){

                int profit= 0;

                if(operationNo % 2 == 0){
                    //Buy is Allowed
                    profit= max( (-prices[index] + next[operationNo+ 1]) , (0 + next[operationNo]) );
                }
                else{
                    profit= max( (+prices[index] + next[operationNo+ 1]) , (0 + next[operationNo]) );
                }

                curr[operationNo]= profit;
            }
            next= curr;
        }

        return next[0];

    }




    int maxProfit(int k, vector<int>& prices) {
        
        //return solvePart3(prices, k);

        //return solve(0, 0, k, prices);    

        //int n= prices.size();
        //vector<vector<int>> dp(n, vector<int>(2*k, -1));
        //return solveMem(0, 0, k, prices, dp);

        //return solveTab(k, prices);

        return solveSpace(k, prices);
    }
};