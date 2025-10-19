#include <iostream>
#include <vector>
#include <numeric>
#include <unordered_map>

using namespace std;

long long solve() {
    int N;
    cin >> N;
    
    long long n_ll = N;
    
    long long total_len_sum = n_ll * (n_ll + 1) * (n_ll + 2) / 6;
    
    unordered_map<long long, long long> prefix_xor_counts;
    
    long long current_xor = 0;
    
    prefix_xor_counts[0]++;
    
    for (int i = 0; i < N; ++i) {
        long long a;
        cin >> a;
        current_xor ^= a;
        prefix_xor_counts[current_xor]++;
    }
    
    long long total_reduction = 0;
    
    // MODIFIED LOOP:
    // We iterate over the map, getting 'pair'
    // 'pair.first' is the xor_value (which we don't use)
    // 'pair.second' is the count 'k'
    for (auto const& pair : prefix_xor_counts) {
        long long k = pair.second; // Get the count
        if (k >= 2) {
            total_reduction += k * (k - 1) * (k + 1) / 6;
        }
    }
    
    return total_len_sum - total_reduction;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        cout << "Case #" << i << ": " << solve() << "\n";
    }
    return 0;
}