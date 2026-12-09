#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

long long comparisons = 0;
long long swaps = 0;

void swapElements(int &a, int &b)
{
    swaps++;
    int temp = a;
    a = b;
    b = temp;
}

void displayArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int partition(int arr[], int low, int high, int n)
{
    int pivot = arr[high];
    cout << "\nPivot Chosen: " << pivot << endl;

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        comparisons++;

        if (arr[j] <= pivot)
        {
            i++;
            swapElements(arr[i], arr[j]);
        }
    }

    swapElements(arr[i + 1], arr[high]);

    cout << "Pivot Position: " << i + 1 << endl;

    cout << "Partitioned Array: ";
    displayArray(arr, n);

    return i + 1;
}

void quickSort(int arr[], int low, int high, int n)
{
    if (low < high)
    {
        int pi = partition(arr, low, high, n);

        quickSort(arr, low, pi - 1, n);
        quickSort(arr, pi + 1, high, n);
    }
}

int main()
{
    int n;

    cout << "===== Flash Sale Product Price Sorting =====\n\n";

    cout << "Enter number of products: ";
    cin >> n;

    int arr[n];

    cout << "Enter product prices:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\nOriginal Product Prices:\n";
    displayArray(arr, n);

    auto start = high_resolution_clock::now();

    quickSort(arr, 0, n - 1, n);

    auto stop = high_resolution_clock::now();

    auto duration = duration_cast<microseconds>(stop - start);

    cout << "\n=========================================\n";
    cout << "Sorted Product Prices:\n";
    displayArray(arr, n);

    cout << "\nPerformance Analysis\n";
    cout << "---------------------\n";
    cout << "Total Comparisons : " << comparisons << endl;
    cout << "Total Swaps       : " << swaps << endl;
    cout << "Execution Time    : " << duration.count() << " microseconds\n";

    cout << "\nCase Study Observation:\n";
    cout << "- Pivot selected as the last element in each partition.\n";
    cout << "- Balanced partitions provide Average/Best Case performance.\n";
    cout << "- Already sorted input with last-element pivot results in Worst Case O(n^2).\n";
    cout << "- Average and Best Case Time Complexity: O(n log n)\n";
    cout << "- Worst Case Time Complexity: O(n^2)\n";

    return 0;
}
