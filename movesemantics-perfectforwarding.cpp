
#include <iostream>
#include <cstring>
#include <chrono>
#include <utility>
using namespace std;
using namespace chrono;

class String
{
private:
    char* data;
    size_t length;

public:
    // Constructor
    String(const char* str = "")
    {
        length = strlen(str);
        data = new char[length + 1];
        strcpy(data, str);
    }

    // Copy Constructor
    String(const String& other)
    {
        length = other.length;
        data = new char[length + 1];
        strcpy(data, other.data);
    }

    // Move Constructor
    String(String&& other) noexcept
    {
        data = other.data;
        length = other.length;
        other.data = nullptr;
        other.length = 0;
    }

    // Copy Assignment Operator
    String& operator=(const String& other)
    {
        if (this != &other)
        {
            delete[] data;

            length = other.length;
            data = new char[length + 1];
            strcpy(data, other.data);
        }
        return *this;
    }

    // Move Assignment Operator
    String& operator=(String&& other) noexcept
    {
        if (this != &other)
        {
            delete[] data;

            data = other.data;
            length = other.length;

            other.data = nullptr;
            other.length = 0;
        }
        return *this;
    }

    // Destructor
    ~String()
    {
        delete[] data;
    }

    void display() const
    {
        if (data != nullptr)
            cout << data << endl;
    }
};

// Perfect Forwarding Function
template <typename T>
String createString(T&& value)
{
    return String(forward<T>(value));
}

int main()
{
    char input[1000];

    cout << "Enter a string: ";
    cin.getline(input, 1000);

    String original(input);

    // Copy Constructor
    cout << "\nCopy Constructor: ";
    String copy = original;
    copy.display();

    // Move Constructor
    cout << "\nMove Constructor: ";
    String temp(input);
    String moved = move(temp);
    moved.display();

    // Copy Assignment
    cout << "\nCopy Assignment: ";
    String assigned;
    assigned = original;
    assigned.display();

    // Move Assignment
    cout << "\nMove Assignment: ";
    String moveAssigned;
    moveAssigned = move(assigned);
    moveAssigned.display();

    // Perfect Forwarding
    cout << "\nPerfect Forwarding Result: ";
    String forwarded = createString(input);
    forwarded.display();

    return 0;
}
