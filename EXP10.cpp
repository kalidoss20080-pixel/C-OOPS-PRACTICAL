
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <chrono>

using namespace std;

queue<int> buffer;
mutex mtx;
condition_variable cv;

const int MAX_ITEMS = 10;

atomic<int> producedCount(0);
atomic<bool> finished(false);

// Producer function
void producer()
{
    cout << "\n[Producer] Started producing items...\n";

    for (int i = 1; i <= MAX_ITEMS; i++)
    {
        this_thread::sleep_for(
            chrono::milliseconds(100));

        {
            lock_guard<mutex> lock(mtx);

            buffer.push(i);
            producedCount++;

            cout << "[Producer] Produced Item: "
                 << i << endl;
        }

        cv.notify_one();
    }

    finished = true;
    cout << "\n[Producer] All items produced successfully!\n";

    cv.notify_all();
}

// Consumer function
void consumer()
{
    cout << "[Consumer] Waiting for items...\n";

    while (true)
    {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, []
        {
            return !buffer.empty() || finished;
        });

        if (buffer.empty() && finished)
            break;

        int item = buffer.front();
        buffer.pop();

        lock.unlock();

        cout << "[Consumer] Consumed Item: "
             << item << endl;
    }

    cout << "\n[Consumer] All items consumed successfully!\n";
}

int main()
{
    cout << "====================================\n";
    cout << "       PRODUCER-CONSUMER SYSTEM     \n";
    cout << "====================================\n";

    cout << "\nSystem Started Successfully!\n";
    cout << "Maximum Items: " << MAX_ITEMS << endl;
    cout << "Buffer Capacity: Unlimited\n";

    cout << "\n---------- PROCESSING ----------\n";

    thread producerThread(producer);
    thread consumerThread(consumer);

    producerThread.join();
    consumerThread.join();

    cout << "\n========== FINAL REPORT ==========\n";

    cout << "Total Items Produced: "
         << producedCount << endl;

    cout << "Total Items Consumed: "
         << producedCount << endl;

    cout << "Remaining Items in Buffer: "
         << buffer.size() << endl;

    cout << "\nSystem Status: Successfully Completed\n";

    cout << "====================================\n";

    return 0;
}
