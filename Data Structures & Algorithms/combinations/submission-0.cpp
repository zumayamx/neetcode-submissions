class Solution {
   public:
    void helper(int i, vector<vector<int>>& combinations, vector<int>& curr, int n, int k) {
        // THINK ABOUT THIS CONDITION,
        // I EXECUTES WHEN i IS GREATER
        // THAN OUR CURRENT COMBINATION
        // FOR EXAMPLE [1, 2], IN THAT
        // CALL i VALUE IS 3, BUT THIS
        // CONDITION EXECUTES, SO BACK
        // IN THE BACKTRACKING, WE POP
        // OUT 2, AND THE NEXT CALL i
        // VALUE IS 3, WHICH IS CORRECT.
        if ((int)curr.size() == k) {
            combinations.push_back(curr);
            return;
        }

        // THIS CONDITION IS TO
        // NO GO OUT OF BOUDS,
        // TAKE A LOOK AT THE
        // PATH WHERE YOU OMIT
        // ANY NUMBER, IN THAT
        // PATH i INCREASES UP TO
        // n + 1, WHICH IS INCORRECT
        // FOR THE PROBLEM, THERE IS 
        // NOTHING TO DO WITH THAT
        // SO RETURN
        if (i > n) return;

        curr.push_back(i);
        helper(i + 1, combinations, curr, n, k);

        curr.pop_back();
        helper(i + 1, combinations, curr, n, k);
    }

    vector<vector<int>> combine(int n, int k) {
        vector<vector<int>> combinations;
        vector<int> curr;

        helper(1, combinations, curr, n, k);

        return combinations;
    }
};