
#include <iostream>
#include <string>
using namespace std;

int linear(int rank[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (rank[i] == x) {
            return i;
        }
    }

    return -1;
}

int binary(int rank[], int n, int x) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (rank[mid] == x) {
            return mid;
        }

        if (rank[mid] < x) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}

int interpolate(int rank[], int n, int x) {
    int low = 0;
    int high = n - 1;

    while (low <= high && x >= rank[low] && x <= rank[high]) {

        if (rank[low] == rank[high]) {
            if (rank[low] == x)
                return low;

            return -1;
        }

        int pos = low + ((x - rank[low]) *
                  (high - low)) / (rank[high] - rank[low]);

        if (rank[pos] == x)
            return pos;

        if (rank[pos] < x)
            low = pos + 1;
        else
            high = pos - 1;
    }

    return -1;
}

int main() {

    string name[9];
    int rank[9];
    int n;

    int choice;

    cout << "CAREER PREFERENCE ANALYZER" << endl;

    cout << "Choose your career path:" << endl;
    cout << "1. Academia" << endl;
    cout << "2. Industry" << endl;

    cin >> choice;

    string reason;

    cin.ignore();

    if (choice == 1) {

        n = 5;

        cout << "You selected Academia" << endl;

        reason = "I prefer research, teaching and academic development.";

        name[0] = "University Professor/Lecturer";
        name[1] = "Research Scientist";
        name[2] = "Research Assistant";
        name[3] = "PhD Researcher";
        name[4] = "Academic Researcher";
    }

    else if (choice == 2) {

        n = 9;

        cout << "You selected Industry" << endl;

        reason = "I prefer developing real world AI systems and working on practical technology projects.";

        name[0] = "AI Engineer";
        name[1] = "Software Engineer";
        name[2] = "Data Scientist";
        name[3] = "Machine Learning Engineer";
        name[4] = "DevOps Engineer";
        name[5] = "Data Engineer";
        name[6] = "Cybersecurity Engineer";
        name[7] = "Project Manager";
        name[8] = "Cloud Engineer";
    }

    else {
        cout << "Invalid choice";
        return 0;
    }

    cout << "Reason for your selection: " << reason << endl;

    cout << "Write one line explaining your choice: ";
    getline(cin, reason);

    cout << "\nYour explanation: " << reason << endl;

    cout << "\nRank the following positions:" << endl;

    for (int i = 0; i < n; i++) {

        cout << name[i] << ": ";
        cin >> rank[i];
    }

    cout << "\nYOUR CAREER RANKINGS" << endl;

    for (int i = 0; i < n; i++) {
        cout << rank[i] << ". " << name[i] << endl;
    }

    int x;

    cout << "\nEnter rank to search (1 to " << n << "): ";
    cin >> x;

    cout << "\nSEARCHING RESULTS" << endl;

    int p = linear(rank, n, x);

    if (p != -1)
        cout << "Linear Search: " << name[p] << endl;
    else
        cout << "Linear Search: Not found" << endl;

    int r[9];
    string names[9];

    for (int i = 0; i < n; i++) {
        r[i] = rank[i];
        names[i] = name[i];
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (r[j] > r[j + 1]) {
                swap(r[j], r[j + 1]);
                swap(names[j], names[j + 1]);
            }
        }
    }

    p = binary(r, n, x);

    if (p != -1)
        cout << "Binary Search: " << names[p] << endl;
    else
        cout << "Binary Search: Not found" << endl;

    p = interpolate(r, n, x);

    if (p != -1)
        cout << "Interpolation Search: " << names[p] << endl;
    else
        cout << "Interpolation Search: Not found" << endl;

    return 0;
}
