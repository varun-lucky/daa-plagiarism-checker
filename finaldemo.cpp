#include <bits/stdc++.h>
using namespace std;

// -------- READ FILE --------
string readFile(const string &path) {
    ifstream file(path);
    if (!file.is_open()) return "";

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// -------- CLEAN TEXT --------
string cleanText(string text) {
    for (char &c : text) {
        if (isalnum(c))
            c = tolower(c);
        else
            c = ' ';
    }
    return text;
}

// -------- TOKENIZE --------
unordered_set<string> getWordSet(string text) {
    text = cleanText(text);
    stringstream ss(text);
    unordered_set<string> words;
    string word;

    while (ss >> word) {
        if (word.length() > 2)
            words.insert(word);
    }
    return words;
}

// -------- SPLIT INTO SENTENCES --------
vector<string> splitSentences(const string &text) {
    vector<string> sentences;
    string current;

    for (char c : text) {
        current += c;
        if (c == '.' || c == '!' || c == '?') {
            if (current.length() > 10)
                sentences.push_back(current);
            current.clear();
        }
    }

    if (!current.empty() && current.length() > 10)
        sentences.push_back(current);

    return sentences;
}

// -------- JACCARD SIMILARITY --------
double sentenceSimilarity(const string &a, const string &b) {
    unordered_set<string> s1 = getWordSet(a);
    unordered_set<string> s2 = getWordSet(b);

    if (s1.empty() || s2.empty()) return 0;

    int common = 0;
    for (auto &w : s1) {
        if (s2.count(w)) common++;
    }

    int total = s1.size() + s2.size() - common;
    return (double)common / total * 100.0;
}

// -------- KMP LPS --------
vector<int> computeLPS(const string &pattern) {
    int n = pattern.size();
    vector<int> lps(n, 0);

    int len = 0;
    for (int i = 1; i < n;) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0)
                len = lps[len - 1];
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

// -------- KMP SEARCH --------
bool KMPSearch(const string &text, const string &pattern) {
    if (pattern.empty()) return false;

    vector<int> lps = computeLPS(pattern);
    int i = 0, j = 0;

    while (i < text.size()) {
        if (text[i] == pattern[j]) {
            i++; j++;
        }

        if (j == pattern.size()) {
            return true;
        } else if (i < text.size() && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    return false;
}

// -------- MAIN COMPARISON --------
void compareFiles(const string &mainFile, const vector<string> &files) {

    string raw1 = readFile(mainFile);
    vector<string> sentences1 = splitSentences(raw1);

    if (sentences1.size() > 100)
        sentences1.resize(100);

    for (const string &file : files) {

        string raw2 = readFile(file);
        vector<string> sentences2 = splitSentences(raw2);

        if (sentences2.size() > 100)
            sentences2.resize(100);

        int total = sentences1.size();
        int matchedCount = 0;
        string matchedLines = "";

        for (auto &s1 : sentences1) {

            string pattern = cleanText(s1);
            if (pattern.length() < 10) continue;

            bool exactMatch = KMPSearch(cleanText(raw2), pattern);

            double bestSimilarity = 0;

            // fallback similarity check
            for (auto &s2 : sentences2) {
                double sim = sentenceSimilarity(s1, s2);
                if (sim > bestSimilarity)
                    bestSimilarity = sim;
            }

            // FINAL DECISION
            if (exactMatch || bestSimilarity >= 40.0) {

                matchedCount++;

                string safe;
                for (char c : s1) {
                    if (c != ',' && c != '|')
                        safe += c;
                }

                matchedLines += safe + "|";
            }
        }

        double percent = total ? (matchedCount * 100.0 / total) : 0;

        cout << "File: " << file << endl;
        cout << "Matched Sentences: " << matchedCount << "/" << total << endl;
        cout << "Similarity: " << percent << "%" << endl;
        cout << "Matched Lines: " << endl;
        cout << matchedLines << endl;
        cout << "-----------------------------------" << endl;
    }
}

// -------- MAIN --------
int main(int argc, char* argv[]) {

    if (argc < 3) {
        cout << "Usage: compare.exe mainfile file1 file2 ..." << endl;
        return 1;
    }

    string mainFile = argv[1];
    vector<string> files;

    for (int i = 2; i < argc; i++) {
        files.push_back(argv[i]);
    }

    compareFiles(mainFile, files);

    return 0;
}