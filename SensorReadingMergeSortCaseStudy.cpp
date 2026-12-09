#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

long long comparisons = 0;
long long memoryUsed = 0;

void merge(vector<int> &arr, int left, int mid, int right)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;

    memoryUsed += (leftSize + rightSize) * sizeof(int);

    vector<int> leftArray(leftSize);
    vector<int> rightArray(rightSize);

    for (int i = 0; i < leftSize; i++)
        leftArray[i] = arr[left + i];

    for (int i = 0; i < rightSize; i++)
        rightArray[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;

    while (i < leftSize && j < rightSize)
    {
        comparisons++;

        if (leftArray[i] <= rightArray[j])
            arr[k++] = leftArray[i++];
        else
            arr[k++] = rightArray[j++];
    }

    while (i < leftSize)
        arr[k++] = leftArray[i++];

    while (j < rightSize)
        arr[k++] = rightArray[j++];
}

void mergeSort(vector<int> &arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = (left + right) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

vector<int> mergeBatches(vector<int> first, vector<int> second)
{
    vector<int> merged;

    int i = 0, j = 0;

    while (i < first.size() && j < second.size())
    {
        comparisons++;

        if (first[i] <= second[j])
            merged.push_back(first[i++]);
        else
            merged.push_back(second[j++]);
    }

    while (i < first.size())
        merged.push_back(first[i++]);

    while (j < second.size())
        merged.push_back(second[j++]);

    memoryUsed += merged.size() * sizeof(int);

    return merged;
}

void display(vector<int> arr)
{
    for (int value : arr)
        cout << value << " ";

    cout << endl;
}

int main()
{
    int batches;

    cout << "===== Sensor Reading Stream Sorting =====\n\n";

    cout << "Enter number of sensor batches: ";
    cin >> batches;

    vector<vector<int>> sensorBatches(batches);

    for (int i = 0; i < batches; i++)
    {
        int n;

        cout << "\nEnter number of readings in Batch " << i + 1 << ": ";
        cin >> n;

        sensorBatches[i].resize(n);

        cout << "Enter the readings: ";

        for (int j = 0; j < n; j++)
            cin >> sensorBatches[i][j];
    }

    cout << "\nOriginal Sensor Batches\n";

    for (int i = 0; i < batches; i++)
    {
        cout << "Batch " << i + 1 << ": ";
        display(sensorBatches[i]);
    }

    auto start = high_resolution_clock::now();

    cout << "\nSorted Batches\n";

    for (int i = 0; i < batches; i++)
    {
        mergeSort(sensorBatches[i], 0, sensorBatches[i].size() - 1);

        cout << "Batch " << i + 1 << ": ";
        display(sensorBatches[i]);
    }

    vector<int> finalList = sensorBatches[0];

    cout << "\nMerge Process\n";

    for (int i = 1; i < batches; i++)
    {
        cout << "Merging Batch " << i
             << " and Batch " << i + 1 << endl;

        finalList = mergeBatches(finalList, sensorBatches[i]);

        cout << "Current Result: ";
        display(finalList);
        cout << endl;
    }

    auto stop = high_resolution_clock::now();

    auto timeTaken = duration_cast<microseconds>(stop - start);

    cout << "\nFinal Sorted Sensor Readings\n";
    display(finalList);

    cout << "\nPerformance Details\n";
    cout << "Comparisons      : " << comparisons << endl;
    cout << "Execution Time   : " << timeTaken.count() << " microseconds" << endl;
    cout << "Memory Used      : " << memoryUsed << " bytes" << endl;

    cout << "\nTime Complexity\n";
    cout << "Best Case    : O(n log n)" << endl;
    cout << "Average Case : O(n log n)" << endl;
    cout << "Worst Case   : O(n log n)" << endl;
    cout << "Auxiliary Space : O(n)" << endl;

    return 0;
}
