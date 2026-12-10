class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int ROWS = obstacleGrid.size();
        int COLS = obstacleGrid[0].size();
        
        // Si start o end están bloqueados, no hay camino
        if (obstacleGrid[0][0] == 1 || obstacleGrid[ROWS - 1][COLS - 1] == 1) {
            return 0;
        }
        
        // dp[i][j] = número de caminos desde (i,j) hasta (ROWS-1, COLS-1)
        vector<vector<long long>> dp(ROWS, vector<long long>(COLS, 0));
        dp[ROWS - 1][COLS - 1] = 1; // Destino: hay exactamente 1 forma de "llegar"
        
        // Llena la última fila (solo puedes ir a la derecha)
        for (int c = COLS - 2; c >= 0; c--) {
            if (obstacleGrid[ROWS - 1][c] == 1) {
                dp[ROWS - 1][c] = 0;
            } else {
                dp[ROWS - 1][c] = dp[ROWS - 1][c + 1];
            }
        }
        
        // Llena la última columna (solo puedes ir hacia abajo)
        for (int r = ROWS - 2; r >= 0; r--) {
            if (obstacleGrid[r][COLS - 1] == 1) {
                dp[r][COLS - 1] = 0;
            } else {
                dp[r][COLS - 1] = dp[r + 1][COLS - 1];
            }
        }
        
        // Llena el resto de la grilla
        for (int r = ROWS - 2; r >= 0; r--) {
            for (int c = COLS - 2; c >= 0; c--) {
                if (obstacleGrid[r][c] == 1) {
                    dp[r][c] = 0;
                } else {
                    dp[r][c] = dp[r + 1][c] + dp[r][c + 1];
                }
            }
        }
        
        return dp[0][0];
    }
};