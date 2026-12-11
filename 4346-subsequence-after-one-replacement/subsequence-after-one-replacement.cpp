class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();

        if (m > n) return false;

        vector<int> left(m), right(m);

        // Find earliest matching positions
        int j = 0;

        for (int i = 0; i < m; i++) {
            while (j < n && s[i] != t[j])
                j++;

            if (j == n)
                left[i] = n;
            else
                left[i] = j++;
        }

        // Already a subsequence
        if (left[m - 1] != n)
            return true;

        // Find latest matching positions from right
        j = n - 1;

        for (int i = m - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j])
                j--;

            if (j < 0)
                right[i] = -1;
            else
                right[i] = j--;
        }

        // Try replacing each character once
        for (int i = 0; i < m; i++) {
            int before = (i == 0) ? -1 : left[i - 1];
            int after = (i == m - 1) ? n : right[i + 1];

            if (before + 1 < after)
                return true;
        }

        return false;
    }
};