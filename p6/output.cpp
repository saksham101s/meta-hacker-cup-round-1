#include <iostream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

string solve() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<vector<bool>> dpA(N, vector<bool>(N));
    vector<vector<bool>> dpB(N, vector<bool>(N));

    vector<vector<bool>> winA_exists(N, vector<bool>(N, false));
    vector<vector<bool>> winB_exists(N, vector<bool>(N, false));

    vector<int> prefA(N + 1, 0);
    vector<int> prefB(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        prefA[i + 1] = prefA[i] + (S[i] == 'A');
        prefB[i + 1] = prefB[i] + (S[i] == 'B');
    }

    auto hasA = [&](int l, int r) { return (prefA[r + 1] - prefA[l]) > 0; };
    auto hasB = [&](int l, int r) { return (prefB[r + 1] - prefB[l]) > 0; };

    for (int len = 1; len <= N; ++len) {
        for (int l = 0; l <= N - len; ++l) {
            int r = l + len - 1;

            bool canA_win_move = false;
            if (len > 1) {
                canA_win_move = winA_exists[l + 1][r];
                if (S[l] == 'A' && !dpB[l + 1][r]) {
                    canA_win_move = true;
                }
            }
            winA_exists[l][r] = canA_win_move;

            bool canB_win_move = false;
            if (len > 1) {
                canB_win_move = winB_exists[l][r - 1];
                if (S[r] == 'B' && !dpA[l][r - 1]) {
                    canB_win_move = true;
                }
            }
            winB_exists[l][r] = canB_win_move;
            
            bool canA_win = (S[r] == 'A') || winA_exists[l][r];
            
            bool canB_win = (S[l] == 'B') || winB_exists[l][r];

            bool has_A = hasA(l, r);
            bool has_B = hasB(l, r);

            if (has_A && has_B) {
                dpA[l][r] = canA_win;
                dpB[l][r] = canB_win;
            } else if (has_A) {
                dpA[l][r] = canA_win;
                dpB[l][r] = !canA_win;
            } else if (has_B) {
                dpB[l][r] = canB_win;
                dpA[l][r] = !canB_win;
            } else {
                dpA[l][r] = false;
                dpB[l][r] = false;
            }
        }
    }

    if (dpA[0][N - 1]) {
        return "Alice";
    } else {
        return "Bob";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        cout << "Case #" << i << ": " << solve() << endl;
    }
    return 0;
}