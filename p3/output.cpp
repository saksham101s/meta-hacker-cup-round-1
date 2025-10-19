#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

void solve() {
    int n, a, b;
    cin >> n >> a >> b;

    long long first_n_product = 0;
    for (int i = a; i >= 1; --i) {
        if (b % i == 0) {
            first_n_product = i;
            break;
        }
    }

    if (first_n_product == 0) {
        // This case should not happen based on the problem statement
        // that a solution always exists. But as a fallback:
        first_n_product = 1;
    }

    long long second_n_product = b / first_n_product;

    cout << first_n_product;
    for (int i = 0; i < n - 1; ++i) {
        cout << " " << 1;
    }

    cout << " " << second_n_product;
    for (int i = 0; i < n - 1; ++i) {
        cout << " " << 1;
    }
    cout << endl;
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

