#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

// Function to solve a single test case
void solve(int case_num) {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    // The required ladder height is the maximum vertical distance
    // between any two adjacent platforms.
    int max_ladder_height = 0;

    // If there's only one platform, no ladder is needed.
    if (n > 1) {
        // Iterate through adjacent platforms to find the max height difference.
        for (int i = 0; i < n - 1; ++i) {
            // The vertical distance between platform i and i+1 is the absolute
            // difference of their heights.
            int diff = std::abs(a[i] - a[i + 1]);
            
            // Keep track of the maximum difference found so far.
            max_ladder_height = std::max(max_ladder_height, diff);
        }
    }

    std::cout << "Case #" << case_num << ": " << max_ladder_height << std::endl;
}

int main() {
    // Fast I/O for competitive programming
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t; // Read the number of test cases
    for (int i = 1; i <= t; ++i) {
        solve(i);
    }

    return 0;
}
