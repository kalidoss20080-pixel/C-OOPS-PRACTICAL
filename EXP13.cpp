
import pipeline;

#include <iostream>
#include <vector>
using namespace std;

int main()
{
    vector<int> data = {-5, 10, 20, -3, 15, 30};

    vector<int> result = processData(data);

    cout << "====================================\n";
    cout << "        DATA PIPELINE PROCESSOR     \n";
    cout << "====================================\n";

    cout << "\nOriginal Data: ";

    for (int value : data)
    {
        cout << value << " ";
    }

    cout << "\n\nProcessing Steps:\n";
    cout << "1. Filtering negative numbers.\n";
    cout << "2. Selecting positive numbers.\n";
    cout << "3. Multiplying each number by 2.\n";

    cout << "\nProcessed Data: ";

    for (int value : result)
    {
        cout << value << " ";
    }

    cout << "\n\n========== PROCESSING SUMMARY ==========\n";

    cout << "Total Original Elements: "
         << data.size() << endl;

    cout << "Total Processed Elements: "
         << result.size() << endl;

    cout << "Negative Elements Removed: "
         << data.size() - result.size() << endl;

    cout << "\nProcessing Completed Successfully!\n";
    cout << "====================================\n";

    return 0;
}
