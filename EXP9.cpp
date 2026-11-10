
#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

// Observer interface
class Observer
{
public:
    virtual void notify(const string& message) = 0;
    virtual ~Observer() {}
};

// Email notification observer
class EmailNotification : public Observer
{
private:
    string email;

public:
    EmailNotification(string e)
    {
        email = e;
    }

    void notify(const string& message) override
    {
        cout << "Email sent to " << email
             << ": " << message << endl;
    }
};

// SMS notification observer
class SMSNotification : public Observer
{
private:
    string phoneNumber;

public:
    SMSNotification(string number)
    {
        phoneNumber = number;
    }

    void notify(const string& message) override
    {
        cout << "SMS sent to " << phoneNumber
             << ": " << message << endl;
    }
};

// Factory class for creating notifications
class NotificationFactory
{
public:
    static shared_ptr<Observer> createNotification(
        const string& type,
        const string& receiver)
    {
        if (type == "EMAIL")
        {
            return make_shared<EmailNotification>(receiver);
        }
        else if (type == "SMS")
        {
            return make_shared<SMSNotification>(receiver);
        }

        return nullptr;
    }
};

// Singleton Event Manager
class EventManager
{
private:
    vector<shared_ptr<Observer>> observers;

    EventManager()
    {
    }

public:
    EventManager(const EventManager&) = delete;
    EventManager& operator=(const EventManager&) = delete;

    static EventManager& getInstance()
    {
        static EventManager instance;
        return instance;
    }

    void subscribe(shared_ptr<Observer> observer)
    {
        if (observer != nullptr)
        {
            observers.push_back(observer);
        }
    }

    void triggerEvent(const string& message)
    {
        cout << "\nEvent Triggered: "
             << message << endl;

        cout << "Sending Notifications...\n";

        for (auto observer : observers)
        {
            observer->notify(message);
        }
    }

    // Additional function
    int getSubscriberCount()
    {
        return observers.size();
    }
};

int main()
{
    // Access Singleton EventManager
    EventManager& manager = EventManager::getInstance();

    // Create observers using Factory Pattern
    shared_ptr<Observer> emailUser =
        NotificationFactory::createNotification(
            "EMAIL",
            "arun@gmail.com");

    shared_ptr<Observer> smsUser =
        NotificationFactory::createNotification(
            "SMS",
            "9876543210");

    // Subscribe observers
    manager.subscribe(emailUser);
    manager.subscribe(smsUser);

    // Trigger college cultural event
    manager.triggerEvent(
        "Annual college cultural fest starts tomorrow!");

    // Additional College Event Information
    cout << "\n----- COLLEGE EVENT INFORMATION -----" << endl;

    cout << "Event Name: Annual Cultural Fest" << endl;
    cout << "Event Status: CONFIRMED" << endl;

    cout << "Total Subscribers: "
         << manager.getSubscriberCount() << endl;

    cout << "Notification Status: SUCCESSFUL" << endl;
    cout << "College Event Management: ACTIVE" << endl;

    cout << "\nThank you for using the College Notification System!" << endl;

    return 0;
}
