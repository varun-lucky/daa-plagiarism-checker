#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<set>
using namespace std;

// Member 2 - Riya Part
// Preprocessing & Tokenization Module

string cleanText(string text) {
    string result = "";
    for(int i = 0; i < (int)text.length(); i++) {
        char c = text[i];
        if(c == ',' || c == '.' || c == '!' ||
           c == '?' || c == ';' || c == ':' ||
           c == '"' || c == '\'' || c == '-') {
            continue;
        }
        result += (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
    }
    return result;
}

vector<string> tokenize(string text) {
    vector<string> tokens;
    string word = "";
    for(int i = 0; i < (int)text.length(); i++) {
        if(text[i] == ' ' || text[i] == '\t') {
            if(word != "") { tokens.push_back(word); word = ""; }
        } else {
            word += text[i];
        }
    }
    if(word != "") tokens.push_back(word);
    return tokens;
}

// Member 1 - Suryansh Yadav (Project Lead)
// Searching, Sorting & String Matching

void merge(vector<string>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<string> L(n1), R(n2);
    for(int i = 0; i < n1; i++) L[i] = arr[left + i];
    for(int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) arr[k++] = L[i++];
        else              arr[k++] = R[j++];
    }
    while(i < n1) arr[k++] = L[i++];
    while(j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<string>& arr, int left, int right) {
    if(left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void sortTokens(vector<string>& tokens) {
    if(!tokens.empty())
        mergeSort(tokens, 0, (int)tokens.size() - 1);
}

// Member 4 - Rishabh Yadav
// Result Display & Testing Module

void displayTokens(string label, vector<string>& tokens) {
    cout << label << ": ";
    for(int i = 0; i < (int)tokens.size(); i++) {
        cout << tokens[i];
        if(i != (int)tokens.size()-1) cout << ", ";
    }
    cout << endl;
}

void displayResult(string filename, int total, int matched,
                   float similarity, vector<string>& matchedWords) {
    cout << "\n--- Similarity Result: source vs " << filename << " ---" << endl;
    cout << "Total tokens in source   : " << total << endl;
    cout << "Matched tokens           : " << matched << endl;

    cout << "Matched words            : ";
    for(int i = 0; i < (int)matchedWords.size(); i++) {
        cout << matchedWords[i];
        if(i != (int)matchedWords.size()-1) cout << ", ";
    }
    cout << endl;

    cout << "Similarity               : " << similarity << "%" << endl;

    if(similarity >= 70)
        cout << "Result                   : HIGH PLAGIARISM DETECTED" << endl;
    else if(similarity >= 40)
        cout << "Result                   : MODERATE SIMILARITY" << endl;
    else
        cout << "Result                   : LOW / NO PLAGIARISM" << endl;
}

// Member 3 - Varun Pratap Singh
// System Design, File Reading & Integration

string readFile(string filename) {
    ifstream file(filename);
    if(!file.is_open()) {
        cout << "Error: Could not open file '" << filename << "'" << endl;
        return "";
    }
    string content = "", line;
    while(getline(file, line)) content += line + " ";
    file.close();
    return content;
}

void compareWithFile(vector<string>& srcTokensSorted, string suspectFile) {
    string raw = readFile(suspectFile);
    if(raw == "") return;

    raw = cleanText(raw);
    vector<string> suspTokens = tokenize(raw);
    sortTokens(suspTokens);

    multiset<string> suspSet(suspTokens.begin(), suspTokens.end());

    int matched = 0;
    vector<string> matchedWords;

    for(const string& word : srcTokensSorted) {
        auto it = suspSet.find(word);
        if(it != suspSet.end()) {
            matched++;
            matchedWords.push_back(word);
            suspSet.erase(it);
        }
    }

    int total = (int)srcTokensSorted.size();
    float similarity = total > 0 ? ((float)matched / total) * 100.0f : 0.0f;

    displayResult(suspectFile, total, matched, similarity, matchedWords);
}

int main() {
    cout << "===== PLAGIARISM DETECTION SYSTEM =====" << endl;
    cout << "=======================================" << endl;

    string srcFile;
    cout << "\nEnter SOURCE document filename (e.g. doc1.txt): ";
    cin >> srcFile;

    string srcRaw = readFile(srcFile);
    if(srcRaw == "") {
        cout << "Could not read source file. Exiting." << endl;
        return 1;
    }

    cout << "\n--- Preprocessing ---" << endl;
    srcRaw = cleanText(srcRaw);
    vector<string> srcTokens = tokenize(srcRaw);
    displayTokens("Source tokens", srcTokens);

    cout << "\n--- Sorting Tokens ---" << endl;
    sortTokens(srcTokens);
    displayTokens("Source sorted", srcTokens);

    int numSuspects;
    cout << "\nHow many suspect documents to compare against? ";
    cin >> numSuspects;

    if(numSuspects <= 0) {
        cout << "No suspect files entered. Exiting." << endl;
        return 0;
    }

    cout << "\n--- Comparing ---" << endl;
    for(int i = 1; i <= numSuspects; i++) {
        string suspFile;
        cout << "Enter suspect document " << i << " filename: ";
        cin >> suspFile;
        compareWithFile(srcTokens, suspFile);
    }

    cout << "\n=======================================" << endl;
    return 0;
}
