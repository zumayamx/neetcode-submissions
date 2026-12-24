class TimeMap {
    unordered_map<string, vector<pair<int, string>>> listMap;

   public:
    TimeMap() = default;

    void set(string key, string value, int timestamp) {
        listMap[key].push_back({timestamp, value});
    }

    string get(string key, int timestamp) {
        if (!listMap.contains(key)) return "";

        const auto& values = listMap.at(key);
        int n = (int)values.size();

        string value = "";
        int left = 0, right = n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (values[mid].first <= timestamp) {
                value = values[mid].second;
                left = mid + 1;  // Try to find a later valid timestamp
            } else {
                right = mid - 1;
            }
        }

        return value;
    }
};
