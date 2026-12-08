class Solution {
public:

    int solve(string &a, string &b, int i, int j){

        //base case
        if(i == a.length()){
            return b.length() - j;
        }
        if(j == b.length()){
            return a.length() - i;
        }
        int ans= 0;
        
        if(a[i] == b[j]){
            return solve(a, b, i+1, j+1);
        }
        else{
            
            //insert
            int insertAns= 1 + solve(a, b, i, j+1);

            //update
            int updateAns= 1 + solve(a, b, i+1, j+1);

            //delete
            int deleteAns= 1 + solve(a, b, i+1, j);

            ans= min(insertAns, min(updateAns, deleteAns));
        }

        return ans;
    }

    int solveMem(string &a, string &b, int i, int j, vector<vector<int>> &dp){

        //base case
        if(i == a.length()){
            return b.length() - j;
        }
        if(j == b.length()){
            return a.length() - i;
        }
        if(dp[i][j] != -1){
            return dp[i][j];
        }

        int ans= 0;
        
        if(a[i] == b[j]){
            return solveMem(a, b, i+1, j+1, dp);
        }
        else{
            
            //insert
            int insertAns= 1 + solveMem(a, b, i, j+1, dp);

            //update
            int updateAns= 1 + solveMem(a, b, i+1, j+1, dp);

            //delete
            int deleteAns= 1 + solveMem(a, b, i+1, j, dp);

            ans= min(insertAns, min(updateAns, deleteAns));
        }

        return dp[i][j]= ans;

    }





    int minDistance(string word1, string word2) {

        //return solve(word1, word2, 0, 0);    

        vector<vector<int>> dp(word1.length(), vector<int> (word2.length(), -1));
        return solveMem(word1, word2, 0, 0, dp);    




    }
};