#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>

using namespace std;

bool can_visit_all(long long h, int n, const vector<int>& a) {
    int i = 0;
    while (i < n) {
        int j = i;
        long long min_height_in_segment = a[i];

        while (j + 1 < n && abs((long long)a[j] - a[j + 1]) <= h) {
            j++;
            min_height_in_segment = min(min_height_in_segment, (long long)a[j]);
        }

        if (min_height_in_segment > h) {
            return false;
        }

        i = j + 1;
    }

    return true;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    long long max_h = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (a[i] > max_h) {
            max_h = a[i];
        }
    }

    long long low = 0, high = max_h, ans = high;

    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (can_visit_all(mid, n, a)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    cout << ans << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    for (int i = 1; i <= t; ++i) {
        cout << "Case #" << i << ": ";
        solve();
    }

    return 0;
}

