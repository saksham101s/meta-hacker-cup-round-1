#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll power(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

ll modInverse(ll n) {
    return power(n, MOD - 2);
}

ll combinations(ll n_large, ll r_small) {
    if (r_small == 0) return 1;

    ll N = n_large - r_small + 1;
    ll N_minus_1_mod = (N - 1) % MOD;
    
    ll numerator = 1;
    for (ll i = 0; i < r_small; ++i) {
        ll term_simplified = (N_minus_1_mod + r_small - i) % MOD;
        if (term_simplified < 0) term_simplified += MOD;

        numerator = (numerator * term_simplified) % MOD;
    }

    ll denominator = 1;
    for (ll i = 1; i <= r_small; ++i) {
        denominator = (denominator * i) % MOD;
    }

    return (numerator * modInverse(denominator)) % MOD;
}

void generate_divisors(ll num, ll current_divisor, int prime_idx, const vector<pair<ll, ll>>& factors, vector<ll>& divisors) {
    if (prime_idx == factors.size()) {
        divisors.push_back(current_divisor);
        return;
    }

    ll prime = factors[prime_idx].first;
    ll exponent = factors[prime_idx].second;

    ll p_pow = 1;
    for (ll i = 0; i <= exponent; ++i) {
        generate_divisors(num, current_divisor * p_pow, prime_idx + 1, factors, divisors);
        if (i < exponent) {
            // Multiply p_pow by prime; overflow is not expected because p_pow * prime divides B
            p_pow *= prime;
        }
    }
}


void solve_case() {
    ll N, A, B;
    if (!(cin >> N >> A >> B)) return;

    vector<pair<ll, ll>> factors;
    ll temp_B = B;
    for (ll i = 2; i * i <= temp_B; ++i) {
        if (temp_B % i == 0) {
            ll count = 0;
            while (temp_B % i == 0) {
                count++;
                temp_B /= i;
            }
            factors.push_back({i, count});
        }
    }
    if (temp_B > 1) {
        factors.push_back({temp_B, 1});
    }

    vector<ll> divisors;
    generate_divisors(B, 1, 0, factors, divisors);

    ll total_sequences = 0;
    
    ll N_minus_1 = N - 1;

    for (ll P1 : divisors) {
        if (P1 <= A) {
            ll P2 = B / P1;

            ll W1 = 1;
            ll temp_P1 = P1;
            
            for (const auto& factor : factors) {
                ll prime = factor.first;
                ll exponent = 0;
                while (temp_P1 % prime == 0) {
                    exponent++;
                    temp_P1 /= prime;
                }
                if (exponent > 0) {
                    W1 = (W1 * combinations(N_minus_1 + exponent, exponent)) % MOD;
                }
            }

            ll W2 = 1;
            ll temp_P2 = P2;
            for (const auto& factor : factors) {
                ll prime = factor.first;
                ll exponent = 0;
                while (temp_P2 % prime == 0) {
                    exponent++;
                    temp_P2 /= prime;
                }
                if (exponent > 0) {
                    W2 = (W2 * combinations(N_minus_1 + exponent, exponent)) % MOD;
                }
            }
            
            total_sequences = (total_sequences + (W1 * W2) % MOD) % MOD;
        }
    }
    
    cout << total_sequences;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;

    for (int i = 1; i <= T; ++i) {
        cout << "Case #" << i << ": ";
        solve_case();
        cout << "\n";
    }

    return 0;
}