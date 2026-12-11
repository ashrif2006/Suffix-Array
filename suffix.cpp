
#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Suffix
{
    int id; // start index in original string
    int r1;
    int r2;
};

class SuffixArray
{
private:
    string text;
    int n;

    vector<int> rank;
    vector<int> nextRank;

    vector<Suffix> suffixes;
    vector<Suffix> temp;

    // Initialization
    void initializeRanks(); // initial Ranking (the same chars take same Rank)

    // Prefix Doubling
    void buildPairs(int length); 

    // Sorting
    void mergeSortByPair(int left, int right);
    void mergeByPair(int left, int mid, int right);

    void mergeSortById(int left, int right);
    void mergeById(int left, int mid, int right);

    // Rank assignment
    void assignNewRanks();

    // Output
    void printInverseSuffixArray();
    void printSuffixArray(const vector<int>& sa);

    // Termination
    bool allRanksUnique();

    // Final SA construction
    vector<int> buildSuffixArray();

public:
    explicit SuffixArray(const string& input);

    void constructSuffixArray();
};

int main()
{
    string input;

    cout << "Enter string (including $): ";
    cin >> input;

    SuffixArray sa(input);
    sa.constructSuffixArray();

    return 0;
}
