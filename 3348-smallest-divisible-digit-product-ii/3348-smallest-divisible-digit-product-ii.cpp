#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Factors {
        int f2 = 0, f3 = 0, f5 = 0, f7 = 0;
        bool ok = true;
    };

    Factors factorize(long long t) {
        Factors res;
        for (int p : {2, 3, 5, 7}) {
            while (t % p == 0) {
                t /= p;
                if (p == 2) res.f2++;
                else if (p == 3) res.f3++;
                else if (p == 5) res.f5++;
                else res.f7++;
            }
        }
        if (t != 1) res.ok = false;
        return res;
    }

    Factors subDigit(Factors cur, int d) {
        int p2 = 0, p3 = 0, p5 = 0, p7 = 0;
        int x = d;
        while (x % 2 == 0) { p2++; x /= 2; }
        while (x % 3 == 0) { p3++; x /= 3; }
        while (x % 5 == 0) { p5++; x /= 5; }
        while (x % 7 == 0) { p7++; x /= 7; }
        cur.f2 = max(0, cur.f2 - p2);
        cur.f3 = max(0, cur.f3 - p3);
        cur.f5 = max(0, cur.f5 - p5);
        cur.f7 = max(0, cur.f7 - p7);
        return cur;
    }

    // Minimum-length zero-free digit string whose product covers `rem`
    string minDigits(Factors rem) {
        int c7 = rem.f7;
        int c5 = rem.f5;
        int c3 = rem.f3;
        int c2 = rem.f2;

        int n9 = c3 / 2;
        c3 %= 2;

        int n8 = c2 / 3;
        c2 %= 3;

        int n6 = 0, n4 = 0, n2 = 0;
        if (c3 == 1 && c2 == 2) {
            n6 = 1;
            n2 = 1;
            c3 = 0;
            c2 = 0;
        } else if (c3 == 1 && c2 == 1) {
            n6 = 1;
            c3 = 0;
            c2 = 0;
        } else if (c2 == 2) {
            n4 = 1;
            c2 = 0;
        } else if (c2 == 1) {
            n2 = 1;
            c2 = 0;
        }

        string s;
        s.append(c7, '7');
        s.append(c5, '5');
        s.append(n9, '9');
        s.append(n8, '8');
        s.append(n6, '6');
        s.append(n4, '4');
        s.append(c3, '3');
        s.append(n2, '2');
        sort(s.begin(), s.end());
        return s;
    }

    bool isZero(const Factors& f) {
        return f.f2 == 0 && f.f3 == 0 && f.f5 == 0 && f.f7 == 0;
    }

public:
    string smallestNumber(string num, long long t) {
        Factors target = factorize(t);
        if (!target.ok) return "-1";

        int n = (int)num.size();
        vector<Factors> pref(n + 1);
        pref[0] = target;
        int firstZero = n;
        for (int i = 0; i < n; i++) {
            if (num[i] == '0') {
                firstZero = i;
                break;
            }
            pref[i + 1] = subDigit(pref[i], num[i] - '0');
        }

        if (firstZero == n && isZero(pref[n])) {
            return num;
        }

        // Try modifying at index i (only up to firstZero, since prefix must be zero-free)
        for (int i = min(n - 1, firstZero); i >= 0; i--) {
            int startD = (num[i] - '0') + 1;
            for (int d = startD; d <= 9; d++) {
                Factors rem = subDigit(pref[i], d);
                string suffixMin = minDigits(rem);
                int remSlots = n - 1 - i;
                if ((int)suffixMin.size() <= remSlots) {
                    string ans = num.substr(0, i);
                    ans.push_back(char('0' + d));
                    ans.append(remSlots - (int)suffixMin.size(), '1');
                    ans += suffixMin;
                    return ans;
                }
            }
        }

        // Fallback: construct shortest valid number of length > n (if needed)
        string base = minDigits(target);
        if ((int)base.size() >= n + 1) return base;
        return string((n + 1) - (int)base.size(), '1') + base;
    }
};