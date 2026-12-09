class Solution {
public:
    vector<string> mostVisitedPattern(vector<string>& username, vector<int>& timestamp, vector<string>& website) {
        int n = username.size();
        vector<tuple<int, string, string>> records;
        records.reserve(n);
        for (int i = 0; i < n; ++i) {
            records.emplace_back(timestamp[i], username[i], website[i]);
        }
        sort(records.begin(), records.end());
        unordered_map<string, vector<string>> user_visits;
        for (const auto& [time, user, site] : records) {
            user_visits[user].push_back(site);
        }
        map<vector<string>, int> pattern_scores;
        for (const auto& [user, sites] : user_visits) {
            int m = sites.size();
            if (m < 3) continue;
            set<vector<string>> unique_patterns;
            for (int i = 0; i < m - 2; ++i) {
                for (int j = i + 1; j < m - 1; ++j) {
                    for (int k = j + 1; k < m; ++k) {
                        unique_patterns.insert({sites[i], sites[j], sites[k]});
                    }
                }
            }
            
            for (const auto& pattern : unique_patterns) {
                pattern_scores[pattern]++;
            }
        }
        vector<string> best_pattern;
        int max_score = 0;
        for (const auto& [pattern, score] : pattern_scores) {
            if (score > max_score) {
                max_score = score;
                best_pattern = pattern;
            }
        }
        return best_pattern;
    }
};
