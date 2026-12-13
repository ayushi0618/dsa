class Solution {
public:
    string replaceDigits(string s) {
        for (int i = 1; i < static_cast<int>(s.size()); i += 2) {
            s[i] = static_cast<char>(s[i - 1] + (s[i] - '0'));
        }
        return s;
    }
};