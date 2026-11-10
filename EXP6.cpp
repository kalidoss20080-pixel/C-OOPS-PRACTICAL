
#include <iostream>
#include <memory>
using namespace std;

// Resource class
class Resource
{
public:
    Resource()
    {
        cout << "Resource acquired" << endl;
    }

    ~Resource()
    {
        cout << "Resource released" << endl;
    }

    void use()
    {
        cout << "Resource is being used" << endl;
    }

    void showStatus()
    {
        cout << "Resource Status: ACTIVE" << endl;
    }
};

// Manual Smart Pointer using RAII
class MySmartPointer
{
private:
    Resource* ptr;

public:
    MySmartPointer(Resource* p)
    {
        ptr = p;
    }

    ~MySmartPointer()
    {
        delete ptr;
        cout << "Manual smart pointer destroyed" << endl;
    }

    Resource* operator->()
    {
        return ptr;
    }

    // Disable copying to avoid double deletion
    MySmartPointer(const MySmartPointer&) = delete;
    MySmartPointer& operator=(const MySmartPointer&) = delete;
};

int main()
{
    cout << "===== SMART POINTER MANAGEMENT SYSTEM =====" << endl;

    cout << "\n----- Manual RAII Smart Pointer -----" << endl;

    {
        MySmartPointer smartPtr(new Resource());
        smartPtr->use();
    }

    cout << "\n----- unique_ptr -----" << endl;

    {
        unique_ptr<Resource> uniquePtr =
            make_unique<Resource>();

        uniquePtr->use();
    }

    cout << "\n----- shared_ptr -----" << endl;

    {
        shared_ptr<Resource> sharedPtr1 =
            make_shared<Resource>();

        shared_ptr<Resource> sharedPtr2 = sharedPtr1;
        shared_ptr<Resource> sharedPtr3 = sharedPtr1;

        sharedPtr1->use();

        cout << "Shared Pointer Count: "
             << sharedPtr1.use_count() << endl;
    }

    // Additional Resource Monitoring System
    cout << "\n----- RESOURCE MONITORING SYSTEM -----" << endl;

    {
        shared_ptr<Resource> monitor =
            make_shared<Resource>();

        monitor->showStatus();

        shared_ptr<Resource> backup1 = monitor;
        shared_ptr<Resource> backup2 = monitor;

        cout << "Active Owners: "
             << monitor.use_count() << endl;

        backup1.reset();

        cout << "Owners After Reset: "
             << monitor.use_count() << endl;

        cout << "Resource Monitoring Completed!" << endl;
    }

    cout << "\n========================================" << endl;
    cout << " SMART POINTER EXECUTION SUCCESSFUL!" << endl;
    cout << "========================================" << endl;

    return 0;
}
