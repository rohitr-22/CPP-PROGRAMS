
#include <iostream>
using namespace std;

// Unit definitions
struct Meter
{
    static constexpr double factor = 1.0;
};

struct Kilometer
{
    static constexpr double factor = 1000.0;
};

struct Centimeter
{
    static constexpr double factor = 0.01;
};

// Template class for type-safe quantity
template <typename Unit>
class Quantity
{
private:
    double value;

public:
    constexpr Quantity(double v) : value(v) {}

    constexpr double getValue() const
    {
        return value;
    }
};

// Template conversion function
template <typename ToUnit, typename FromUnit>
constexpr Quantity<ToUnit> convert(
    const Quantity<FromUnit>& quantity)
{
    // Convert source unit to base unit (meter)
    double baseValue =
        quantity.getValue() * FromUnit::factor;

    // Convert base unit to target unit
    double convertedValue =
        baseValue / ToUnit::factor;

    return Quantity<ToUnit>(convertedValue);
}

int main()
{
    double distance;

    cout << "Enter distance in meters: ";
    cin >> distance;

    // Create quantity in meters
    Quantity<Meter> inputDistance(distance);

    // Conversion
    auto km = convert<Kilometer>(inputDistance);
    auto cm = convert<Centimeter>(inputDistance);

    cout << "\nDistance in Meters: "
         << inputDistance.getValue() << " m" << endl;

    cout << "Distance in Kilometers: "
         << km.getValue() << " km" << endl;

    cout << "Distance in Centimeters: "
         << cm.getValue() << " cm" << endl;

    return 0;
}
