class Solution {
   public:
    long long minimumHealth(vector<int>& damage, int armor) {
        int maxDamage = 0;
        long long totalDamage = 0;
        for (int& d : damage) {
            maxDamage = max(maxDamage, d);
            totalDamage += d;
        }

        armor = maxDamage < armor ? maxDamage : armor;

        return totalDamage - armor + 1;
    }
};
