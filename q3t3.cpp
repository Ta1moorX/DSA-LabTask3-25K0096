
#include <iostream>
#include <string>
using namespace std;

struct Course {
    int code;
    int room;
    string teacher;
    string timing;
};

int linear(Course a[], int n, int x, int &count) {

    count = 0;

    for (int i = 0; i < n; i++) {

        count++;

        if (a[i].code == x) {
            return i;
        }
    }

    return -1;
}

int binary(Course a[], int n, int x, int &count) {

    int low = 0;
    int high = n - 1;

    count = 0;

    while (low <= high) {

        int mid = (low + high) / 2;

        count++;

        if (a[mid].code == x) {
            return mid;
        }

        if (a[mid].code < x) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}

int interpolate(Course a[], int n, int x, int &count) {

    int low = 0;
    int high = n - 1;

    count = 0;

    while (low <= high &&
           x >= a[low].code &&
           x <= a[high].code) {

        if (a[low].code == a[high].code) {

            count++;

            if (a[low].code == x)
                return low;

            return -1;
        }

        int pos = low + ((x - a[low].code) *
                  (high - low)) /
                  (a[high].code - a[low].code);

        count++;

        if (a[pos].code == x) {
            return pos;
        }

        if (a[pos].code < x) {
            low = pos + 1;
        }
        else {
            high = pos - 1;
        }
    }

    return -1;
}

void display(Course a[], int p) {

    if (p == -1) {
        cout << "Course not found" << endl;
    }
    else {
        cout << "Course code: " << a[p].code << endl;
        cout << "Classroom: " << a[p].room << endl;
        cout << "Teacher: " << a[p].teacher << endl;
        cout << "Timing: " << a[p].timing << endl;
    }
}

void sort(Course a[], int n) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (a[j].code > a[j + 1].code) {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

int main() {

    Course a[8];

    int codes[8] = {104, 101, 108, 103, 106, 102, 107, 105};

    for (int i = 0; i < 8; i++) {

        a[i].code = codes[i];
        a[i].room = 10 + i;
        a[i].teacher = "Teacher " + to_string(i + 1);
        a[i].timing = "9:00 AM";
    }

    Course b[8];

    for (int i = 0; i < 8; i++) {
        b[i] = a[i];
    }

    sort(b, 8);

    Course c[8];

    for (int i = 0; i < 8; i++) {

        c[i].code = (i + 1) * 100;
        c[i].room = 20 + i;
        c[i].teacher = "Teacher " + to_string(i + 1);
        c[i].timing = "10:00 AM";
    }

    int x;

    cout << "Enter course code to search: ";
    cin >> x;

    int count, p;

    cout << "\nUNSORTED DATA" << endl;

    p = linear(a, 8, x, count);

    cout << "Linear Search Comparisons: " << count << endl;
    display(a, p);

    cout << "\nSORTED DATA" << endl;

    p = linear(b, 8, x, count);

    cout << "Linear Search Comparisons: " << count << endl;

    p = binary(b, 8, x, count);

    cout << "Binary Search Comparisons: " << count << endl;

    display(b, p);

    cout << "\nUNIFORMLY DISTRIBUTED DATA" << endl;

    p = linear(c, 8, x, count);

    cout << "Linear Search Comparisons: " << count << endl;

    p = binary(c, 8, x, count);

    cout << "Binary Search Comparisons: " << count << endl;

    p = interpolate(c, 8, x, count);

    cout << "Interpolation Search Comparisons: " << count << endl;

    display(c, p);

    return 0;
}
