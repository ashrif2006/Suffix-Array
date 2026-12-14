
#include <iostream>
#include <cstring>
using namespace std;

struct Suffix
{
    int id;
    int r1;
    int r2;
};

class SuffixArray
{
private:
    char *text;
    int n; // length of the input string

    int *rank; // current rank for each suffix rank[i] = rank of suffix starting at index i
    int *nextRank;

    Suffix *suffixes; // array containing the all suffixes .
    Suffix *temp;     // temporary array used for sorting in merge sort.

    int classes; // # of unique ranks in the current iteration. when classes == n,it's done.

    void initializeRanks()
    {
        for (int i = 0; i < n; i++)
        {
            rank[i] = (text[i] == '$') ? 0 : (unsigned char)text[i] + 1;
        }

        classes = 0;

        bool seen[257] = {false};

        for (int i = 0; i < n; i++)
        {
            if (!seen[rank[i]])
            {
                seen[rank[i]] = true;
                classes++;
            }
        }

        cout << "\nIteration 0\n";
        printInverseSuffixArray();
    }

    void buildPairs(int length)
    {
        for (int i = 0; i < n; i++)
        {
            suffixes[i].id = i;
            suffixes[i].r1 = rank[i];

            if (i + length < n)
                suffixes[i].r2 = rank[i + length];
            else
                suffixes[i].r2 = -1;
        }
    }

    bool compareByPair(Suffix a, Suffix b)
    {
        if (a.r1 != b.r1)
            return a.r1 < b.r1;

        return a.r2 < b.r2;
    }

    void mergeByPair(int left, int mid, int right)
    {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right)
        {
            if (!compareByPair(suffixes[j], suffixes[i]))
                temp[k++] = suffixes[i++];
            else
                temp[k++] = suffixes[j++];
        }

        while (i <= mid)
            temp[k++] = suffixes[i++];

        while (j <= right)
            temp[k++] = suffixes[j++];

        for (int i = left; i <= right; i++)
            suffixes[i] = temp[i];
    }

    void mergeSortByPair(int left, int right)
    {
        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        mergeSortByPair(left, mid);
        mergeSortByPair(mid + 1, right);

        mergeByPair(left, mid, right);
    }

    void assignNewRanks()
    {
        classes = 0;

        for (int i = 0; i < n; i++)
        {
            if (i == 0)
            {
                nextRank[suffixes[i].id] = 0;
                classes++;
            }
            else
            {
                if (suffixes[i].r1 != suffixes[i - 1].r1 ||
                    suffixes[i].r2 != suffixes[i - 1].r2)
                {
                    classes++;
                }

                nextRank[suffixes[i].id] = classes - 1;
            }
        }

        int *swapRank = rank;
        rank = nextRank;
        nextRank = swapRank;
    }

    void mergeById(int left, int mid, int right)
    {
        int i = left;
        int j = mid + 1;
        int k = left;

        while (i <= mid && j <= right)
        {
            if (suffixes[i].id <= suffixes[j].id)
                temp[k++] = suffixes[i++];
            else
                temp[k++] = suffixes[j++];
        }

        while (i <= mid)
            temp[k++] = suffixes[i++];

        while (j <= right)
            temp[k++] = suffixes[j++];

        for (int i = left; i <= right; i++)
            suffixes[i] = temp[i];
    }

    void mergeSortById(int left, int right)
    {
        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        mergeSortById(left, mid);
        mergeSortById(mid + 1, right);

        mergeById(left, mid, right);
    }

    bool allRanksUnique()
    {
        return classes == n;
    }

    void printInverseSuffixArray()
    {
        mergeSortById(0, n - 1);

        cout << "ISA: ";

        for (int i = 0; i < n; i++)
            cout << rank[i] << " ";

        cout << "\n";
    }

    int *buildSuffixArray()
    {
        int *sa = new int[n];

        for (int i = 0; i < n; i++)
            sa[rank[i]] = i;

        return sa;
    }

    void printSuffixArray(int *sa)
    {
        cout << "\nFinal Suffix Array:\n";

        for (int i = 0; i < n; i++)
            cout << sa[i] << " ";

        cout << "\n";
    }

public:
    SuffixArray(char *input)
    {
        n = strlen(input);

        text = new char[n + 1];
        strcpy(text, input);

        rank = new int[n];
        nextRank = new int[n];

        suffixes = new Suffix[n];
        temp = new Suffix[n];

        classes = 0;
    }

    void constructSuffixArray()
    {
        initializeRanks();

        int length = 1;
        int iteration = 1;

        while (!allRanksUnique())
        {
            buildPairs(length);

            mergeSortByPair(0, n - 1);

            assignNewRanks();

            cout << "\nIteration " << iteration << "\n";

            printInverseSuffixArray();

            length *= 2;
            iteration++;
        }

        int *sa = buildSuffixArray();

        printSuffixArray(sa);
    }
};

int main()
{
    char input[1000];

    cout << "Enter string including $: ";
    cin >> input;

    SuffixArray sa(input);

    sa.constructSuffixArray();

    return 0;
}
