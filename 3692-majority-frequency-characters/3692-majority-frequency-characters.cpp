class Solution {
public:
    string majorityFrequencyGroup(string s) {
        unordered_map<char, int> freq;
        for (char c : s) {
            freq[c]++;
        }

        // freqGroups[f] = all characters that appear f times
        unordered_map<int, vector<char>> freqGroups;
        int maxGroupSize = 0;
        int targetFreq = 0; // 紀錄最後選的頻率

        for (auto& [ch, f] : freq) {
            freqGroups[f].push_back(ch);
            int groupSize = (int)freqGroups[f].size();
            if (groupSize > maxGroupSize || 
               (groupSize == maxGroupSize && f > targetFreq)) {
                maxGroupSize = groupSize;
                targetFreq = f;
            }
        }

        string ans;
        for (char c : freqGroups[targetFreq]) {
            ans += c;
        }

        sort(ans.begin(), ans.end());
        return ans;
    }
};
