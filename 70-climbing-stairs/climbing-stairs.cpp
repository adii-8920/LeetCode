class Solution {
public:

    int solveSpace(int n){

        if(n<= 2){
            return n;
        }

        int prev2= 1;//n1 stair
        int prev1= 2;//n2 stairs
        

        for(int i= 3; i<= n; i++){
            int curr= prev1 + prev2;
            prev2= prev1;
            prev1= curr;
        }

        return prev1;
    }

    int climbStairs(int n) {
        
        return solveSpace(n);
    }
};