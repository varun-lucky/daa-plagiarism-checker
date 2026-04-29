#include <bits/stdc++.h>
using namespace std;

// ================= CLEAN TEXT =================
string cleanText(const string &text) {
    string res;
    res.reserve(text.size()); // optimization
    for(char c : text) {
        if(isalnum(c)) res += tolower(c);
        else res += ' ';
    }
    return res;
}

// ================= TOKENIZE =================
vector<string> tokenize(const string &text) {
    vector<string> tokens;
    stringstream ss(text);
    string word;
    while(ss >> word) tokens.push_back(word);
    return tokens;
}

// ================= FILE READ =================
string readFile(const string &path) {
    ifstream file(path);
    if(!file.is_open()) return "";

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// ================= KMP =================
vector<int> buildLPS(const string &pattern) {
    int n = pattern.size();
    vector<int> lps(n, 0);

    for(int i = 1, len = 0; i < n;) {
        if(pattern[i] == pattern[len])
            lps[i++] = ++len;
        else if(len != 0)
            len = lps[len - 1];
        else
            lps[i++] = 0;
    }
    return lps;
}

bool KMPsearch(const string &text, const string &pattern) {
    if(pattern.empty()) return false;

    vector<int> lps = buildLPS(pattern);

    for(int i = 0, j = 0; i < text.size();) {
        if(text[i] == pattern[j]) {
            i++; j++;
        }
        if(j == pattern.size()) return true;
        else if(i < text.size() && text[i] != pattern[j]) {
            if(j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return false;
}

// ================= RABIN-KARP =================
bool rabinKarp(const string &text, const string &pattern) {
    int n = text.size(), m = pattern.size();
    if(m == 0 || m > n) return false;

    const int d = 256, q = 101;

    int h = 1;
    for(int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    int p = 0, t = 0;

    for(int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for(int i = 0; i <= n - m; i++) {
        if(p == t && text.substr(i, m) == pattern)
            return true;

        if(i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if(t < 0) t += q;
        }
    }
    return false;
}

// ================= LCS (Optimized) =================
int LCS(const vector<string> &a, const vector<string> &b) {
    int n = a.size(), m = b.size();

    if(n == 0 || m == 0) return 0;

    // limit size for performance
    if(n > 2000 || m > 2000) return 0;

    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= m; j++) {
            if(a[i - 1] == b[j - 1])
                curr[j] = 1 + prev[j - 1];
            else
                curr[j] = max(prev[j], curr[j - 1]);
        }
        swap(prev, curr);
    }
    return prev[m];
}

// ================= EDIT DISTANCE (Optimized) =================
int editDistance(const string &a, const string &b) {
    int n = a.size(), m = b.size();

    if(n == 0) return m;
    if(m == 0) return n;

    // limit for performance
    if(n > 5000 || m > 5000) return abs(n - m);

    vector<int> prev(m + 1), curr(m + 1);

    for(int j = 0; j <= m; j++) prev[j] = j;

    for(int i = 1; i <= n; i++) {
        curr[0] = i;
        for(int j = 1; j <= m; j++) {
            if(a[i - 1] == b[j - 1])
                curr[j] = prev[j - 1];
            else
                curr[j] = 1 + min({prev[j], curr[j - 1], prev[j - 1]});
        }
        swap(prev, curr);
    }
    return prev[m];
}

// ================= GREEDY MATCH =================
int greedyMatch(vector<string> a, vector<string> b) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    int i = 0, j = 0, match = 0;

    while(i < a.size() && j < b.size()) {
        if(a[i] == b[j]) {
            match++;
            i++; j++;
        } else if(a[i] < b[j]) i++;
        else j++;
    }
    return match;
}

// ================= SIMILARITY =================
double similarityPercent(int lcs, int size1, int size2, int edit, int maxLen) {
    double lcsScore = (double)lcs / min(size1, size2);
    double editScore = 1.0 - ((double)edit / maxLen);

    return (lcsScore * 0.6 + editScore * 0.4) * 100;
}

// ================= MAIN ENGINE =================
void compareFiles(const string &mainFile, const vector<string> &files) {
    string text1 = cleanText(readFile(mainFile));
    vector<string> tokens1 = tokenize(text1);

    for(const string &file : files) {
        string text2 = cleanText(readFile(file));
        vector<string> tokens2 = tokenize(text2);

        int lcs = LCS(tokens1, tokens2);
        int greedy = greedyMatch(tokens1, tokens2);
        int edit = editDistance(text1, text2);

        int maxLen = max(text1.size(), text2.size());

        double percent = similarityPercent(
            lcs,
            tokens1.size(),
            tokens2.size(),
            edit,
            maxLen
        );

        cout << "\nFile: " << file << endl;
        cout << "LCS: " << lcs << endl;
        cout << "Greedy: " << greedy << endl;
        cout << "Edit Distance: " << edit << endl;
        cout << "Match %: " << percent << "%" << endl;

        string pattern = text2.substr(0, min(50, (int)text2.size()));

        if(KMPsearch(text1, pattern))
            cout << "KMP Match Found\n";

        if(rabinKarp(text1, pattern))
            cout << "Rabin-Karp Match Found\n";

        cout << "-------------------------\n";
    }
}
