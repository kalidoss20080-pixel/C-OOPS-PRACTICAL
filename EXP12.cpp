
#include <iostream>
#include <fstream>
#include <cstring>
#include <memory>

using namespace std;

// Custom Allocator
template <typename T>
class CustomAllocator {
public:
    using value_type = T;

    CustomAllocator() {}

    template <typename U>
    CustomAllocator(const CustomAllocator<U>&) {}

    T* allocate(size_t n) {
        cout << "\n[Memory Management] Allocating memory for "
             << n << " object(s)\n";
        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* p, size_t n) {
        cout << "[Memory Management] Deallocating memory\n";
        ::operator delete(p);
    }
};

// File Record
struct FileRecord {
    char fileName[50];
    int fileSize;
};

// Add file record
void addFile() {
    FileRecord file;

    cout << "\n========== ADD NEW FILE ==========\n";

    cout << "Enter File Name: ";
    cin >> file.fileName;

    cout << "Enter File Size (KB): ";
    cin >> file.fileSize;

    ofstream outFile("filesystem.dat", ios::binary | ios::app);

    if (outFile) {
        outFile.write(reinterpret_cast<char*>(&file),
                      sizeof(FileRecord));

        outFile.close();

        cout << "\nFile record added successfully!\n";
        cout << "File Name : " << file.fileName << endl;
        cout << "File Size : " << file.fileSize << " KB\n";
        cout << "Storage Status : Saved Successfully\n";
        cout << "==================================\n";
    } else {
        cout << "Unable to open file.\n";
    }
}

// Display file records
void displayFiles() {
    ifstream inFile("filesystem.dat", ios::binary);

    if (!inFile) {
        cout << "\nNo file records found.\n";
        return;
    }

    FileRecord file;
    int count = 0;
    int totalSize = 0;

    cout << "\n========== FILE SYSTEM RECORDS ==========\n";

    while (inFile.read(reinterpret_cast<char*>(&file),
                       sizeof(FileRecord))) {
        cout << "\nFile Name : " << file.fileName << endl;
        cout << "File Size : " << file.fileSize << " KB\n";
        cout << "File Status : Available\n";
        cout << "-----------------------------------------\n";

        count++;
        totalSize += file.fileSize;
    }

    cout << "\n========== STORAGE SUMMARY ==========\n";
    cout << "Total Number of Files : " << count << endl;
    cout << "Total Storage Used : " << totalSize << " KB\n";
    cout << "=====================================\n";

    inFile.close();
}

// Main Function
int main() {
    int choice;

    cout << "\n====================================\n";
    cout << "       MINI FILE SYSTEM SIMULATOR   \n";
    cout << "====================================\n";
    cout << "Welcome to the File Management System!\n";

    do {
        cout << "\nMINI FILE SYSTEM SIMULATOR\n";
        cout << "1. Add File\n";
        cout << "2. Display Files\n";
        cout << "3. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addFile();
            break;

        case 2:
            displayFiles();
            break;

        case 3:
            cout << "\nExiting File System Simulator...\n";
            cout << "Thank you for using our system!\n";
            cout << "====================================\n";
            break;

        default:
            cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 3);

    return 0;
}
