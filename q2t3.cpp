
#include <iostream>
#include <string>
using namespace std;

struct Activity {
    string name;
    int time;
    int id;
};

void bubble(Activity a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j].time > a[j + 1].time) {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

void selection(Activity a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            if (a[j].time < a[min].time) {
                min = j;
            }
        }

        swap(a[i], a[min]);
    }
}

void insertion(Activity a[], int n) {
    for (int i = 1; i < n; i++) {
        Activity temp = a[i];
        int j = i - 1;

        while (j >= 0 && a[j].time > temp.time) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = temp;
    }
}

void shell(Activity a[], int n) {
    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            Activity temp = a[i];
            int j = i;

            while (j >= gap && a[j - gap].time > temp.time) {
                a[j] = a[j - gap];
                j = j - gap;
            }

            a[j] = temp;
        }
    }
}

void comb(Activity a[], int n) {
    int gap = n;
    bool changed = true;

    while (gap != 1 || changed) {
        gap = gap * 10 / 13;

        if (gap < 1) {
            gap = 1;
        }

        changed = false;

        for (int i = 0; i + gap < n; i++) {
            if (a[i].time > a[i + gap].time) {
                swap(a[i], a[i + gap]);
                changed = true;
            }
        }
    }
}

void display(Activity a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << a[i].name << endl;
    }
}

void showTime(Activity a[], int n) {
    string name;

    cin.ignore();

    cout << "Enter activity name: ";
    getline(cin, name);

    for (int i = 0; i < n; i++) {
        if (a[i].name == name) {
            cout << "Time spent on " << name << ": "
                 << a[i].time << " hours" << endl;
            return;
        }
    }

    cout << "Activity not found" << endl;
}

int linear(Activity a[], int n, string name) {
    for (int i = 0; i < n; i++) {
        if (a[i].name == name) {
            return i;
        }
    }

    return -1;
}

int binary(Activity a[], int n, string name) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (a[mid].name == name) {
            return mid;
        }
        else if (a[mid].name < name) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}

int interpolate(Activity a[], int n, int id) {
    int low = 0;
    int high = n - 1;

    while (low <= high && id >= a[low].id && id <= a[high].id) {

        if (a[high].id == a[low].id) {
            if (a[low].id == id) {
                return low;
            }
            return -1;
        }

        int pos = low + ((id - a[low].id) *
                  (high - low)) / (a[high].id - a[low].id);

        if (a[pos].id == id) {
            return pos;
        }

        if (a[pos].id < id) {
            low = pos + 1;
        }
        else {
            high = pos - 1;
        }
    }

    return -1;
}

int main() {

    int n;

    cout << "DAILY TIME INVESTMENT ANALYZER" << endl;

    cout << "Enter number of activities (minimum 7): ";
    cin >> n;

    while (n < 7 || n > 50) {
        cout << "Enter between 7 and 50 activities: ";
        cin >> n;
    }

    Activity a[50];

    for (int i = 0; i < n; i++) {
        a[i].id = i + 1;

        cout << "Enter activity name: ";
        cin.ignore();

        getline(cin, a[i].name);

        cout << "Enter time in hours: ";
        cin >> a[i].time;
    }

    int choice;

    do {
        cout << "\nMAIN MENU" << endl;
        cout << "1. Sorting" << endl;
        cout << "2. Searching" << endl;
        cout << "3. Most time spent activity" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {

            int s;

            cout << "\nSORTING MENU" << endl;
            cout << "1. Bubble Sort" << endl;
            cout << "2. Selection Sort" << endl;
            cout << "3. Insertion Sort" << endl;
            cout << "4. Shell Sort" << endl;
            cout << "5. Comb Sort" << endl;
            cout << "6. All sorting algorithms" << endl;
            cout << "7. Multiple algorithms" << endl;

            cin >> s;

            Activity b[50];

            for (int i = 0; i < n; i++) {
                b[i] = a[i];
            }

            if (s == 1 || s == 6 || s == 7) {
                bubble(b, n);
                cout << "\nBubble Sort:" << endl;
                display(b, n);
            }

            if (s == 2 || s == 6 || s == 7) {
                for (int i = 0; i < n; i++)
                    b[i] = a[i];

                selection(b, n);
                cout << "\nSelection Sort:" << endl;
                display(b, n);
            }

            if (s == 3 || s == 6 || s == 7) {
                for (int i = 0; i < n; i++)
                    b[i] = a[i];

                insertion(b, n);
                cout << "\nInsertion Sort:" << endl;
                display(b, n);
            }

            if (s == 4 || s == 6 || s == 7) {
                for (int i = 0; i < n; i++)
                    b[i] = a[i];

                shell(b, n);
                cout << "\nShell Sort:" << endl;
                display(b, n);
            }

            if (s == 5 || s == 6 || s == 7) {
                for (int i = 0; i < n; i++)
                    b[i] = a[i];

                comb(b, n);
                cout << "\nComb Sort:" << endl;
                display(b, n);
            }

            if (s == 7) {
                cout << "\nEnter 1 to reveal activity time: ";
                int x;
                cin >> x;

                if (x == 1) {
                    showTime(a, n);
                }
            }
            else if (s >= 1 && s <= 6) {
                cout << "\nEnter 1 to reveal activity time: ";
                int x;
                cin >> x;

                if (x == 1) {
                    showTime(a, n);
                }
            }
        }

        else if (choice == 2) {

            int s;
            string name;

            cout << "\nSEARCHING MENU" << endl;
            cout << "1. Linear Search" << endl;
            cout << "2. Binary Search" << endl;
            cout << "3. Interpolation Search" << endl;
            cout << "4. All Searching Techniques" << endl;
            cout << "5. Any Two Techniques" << endl;

            cin >> s;

            cout << "Enter activity name: ";
            cin.ignore();
            getline(cin, name);

            int x = -1;

            if (s == 1 || s == 4 || s == 5) {
                x = linear(a, n, name);

                if (x != -1)
                    cout << "Linear Search: Preference found: " << name << endl;
                else
                    cout << "Linear Search: Not found" << endl;
            }

            if (s == 2 || s == 4 || s == 5) {

                Activity b[50];

                for (int i = 0; i < n; i++)
                    b[i] = a[i];

                for (int i = 0; i < n - 1; i++) {
                    for (int j = 0; j < n - i - 1; j++) {
                        if (b[j].name > b[j + 1].name)
                            swap(b[j], b[j + 1]);
                    }
                }

                x = binary(b, n, name);

                if (x != -1)
                    cout << "Binary Search: Preference found: " << name << endl;
                else
                    cout << "Binary Search: Not found" << endl;
            }

            if (s == 3 || s == 4 || s == 5) {

                int id = linear(a, n, name);

                if (id != -1) {
                    x = interpolate(a, n, a[id].id);
                }

                if (x != -1)
                    cout << "Interpolation Search: Preference found: " << name << endl;
                else
                    cout << "Interpolation Search: Not found" << endl;
            }

            if (x != -1) {
                cout << "Do you want to know how much time? (1=yes): ";
                int k;
                cin >> k;

                if (k == 1) {
                    int z = linear(a, n, name);

                    if (z != -1)
                        cout << "Time spent on " << name << ": "
                             << a[z].time << " hours" << endl;
                }
            }
        }

        else if (choice == 3) {

            int max = 0;

            for (int i = 1; i < n; i++) {
                if (a[i].time > a[max].time) {
                    max = i;
                }
            }

            cout << "You usually spend the most time on: "
                 << a[max].name << endl;

            cout << "Do you want to know how much time? (1=yes): ";

            int x;
            cin >> x;

            if (x == 1) {
                cout << "Total time spent on " << a[max].name
                     << ": " << a[max].time << " hours" << endl;
            }
        }

    } while (choice != 4);

    return 0;
}
