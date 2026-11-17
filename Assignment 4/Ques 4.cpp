#include <iostream>
#include <queue>
#include <string>
using namespace std;

void firstNonRepeating(string stream) {
    int freq[26] = {0};
    queue<char> q;

    for (char ch : stream) {
        if (ch == ' ') continue;

        freq[ch - 'a']++;
        q.push(ch);

        while (!q.empty() && freq[q.front() - 'a'] > 1) {
            q.pop();
        }

        if (q.empty()) {
            cout << -1 << " ";
        } else {
            cout << q.front() << " ";
        }
    }
    cout << endl;
}

int main() {
    string input = "aabc";
    firstNonRepeating(input);
    return 0;
}