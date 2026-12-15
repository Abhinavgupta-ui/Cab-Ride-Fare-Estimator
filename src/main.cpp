#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <limits>
#include <cmath>

using namespace std;

// Stores and validates the details of one trip.
class Trip {
private:
    double distanceKm;
    double travelTimeMinutes;
    bool peakHour;

public:
    Trip(double distance, double time, bool isPeak)
        : distanceKm(distance),
          travelTimeMinutes(time),
          peakHour(isPeak) {
        if (!isfinite(distanceKm) || !isfinite(travelTimeMinutes) ||
            distanceKm < 0 || travelTimeMinutes < 0) {
            throw invalid_argument(
                "Distance and travel time must be valid non-negative numbers."
            );
        }
    }

    double getDistance() const { return distanceKm; }
    double getTravelTime() const { return travelTimeMinutes; }
    bool isPeakHour() const { return peakHour; }
};

// Abstract base class.
class Ride {
protected:
    const double minimumFare;
    const double surgeMultiplier;

    Ride(double minFare, double surge = 1.5)
        : minimumFare(minFare), surgeMultiplier(surge) {}

    double applySurgeAndMinimum(double amount, const Trip& trip) const {
        if (trip.isPeakHour()) {
            amount *= surgeMultiplier;
        }

        return (amount < minimumFare) ? minimumFare : amount;
    }

public:
    virtual double fare(const Trip& trip) const = 0;
    virtual string rideName() const = 0;
    virtual double baseFare(const Trip& trip) const = 0;

    virtual ~Ride() = default;
};

class MiniRide : public Ride {
public:
    MiniRide() : Ride(50.0) {}

    double baseFare(const Trip& trip) const override {
        return 30.0 + (10.0 * trip.getDistance());
    }

    double fare(const Trip& trip) const override {
        return applySurgeAndMinimum(baseFare(trip), trip);
    }

    string rideName() const override { return "Mini"; }
};

class SedanRide : public Ride {
public:
    SedanRide() : Ride(80.0) {}

    double baseFare(const Trip& trip) const override {
        return 50.0 + (15.0 * trip.getDistance());
    }

    double fare(const Trip& trip) const override {
        return applySurgeAndMinimum(baseFare(trip), trip);
    }

    string rideName() const override { return "Sedan"; }
};

class PoolRide : public Ride {
private:
    static constexpr double sharingDiscount = 0.20;

public:
    PoolRide() : Ride(30.0) {}

    double baseFare(const Trip& trip) const override {
        const double fareBeforeDiscount =
            20.0 + (8.0 * trip.getDistance());

        return fareBeforeDiscount * (1.0 - sharingDiscount);
    }

    double fare(const Trip& trip) const override {
        return applySurgeAndMinimum(baseFare(trip), trip);
    }

    string rideName() const override { return "Pool"; }
};

int main() {
    try {
        double distance, time;
        int peakChoice;

        cout << "============================================\n";
        cout << "       CAB RIDE FARE ESTIMATOR\n";
        cout << "          Surge Pricing System\n";
        cout << "============================================\n\n";

        cout << "Enter trip distance (in km): ";
        if (!(cin >> distance)) {
            throw invalid_argument("Please enter a valid distance.");
        }

        cout << "Enter travel time (in minutes): ";
        if (!(cin >> time)) {
            throw invalid_argument("Please enter a valid travel time.");
        }

        cout << "Is this a peak-hour trip? (1 = Yes, 0 = No): ";
        if (!(cin >> peakChoice) || (peakChoice != 0 && peakChoice != 1)) {
            throw invalid_argument("Peak-hour choice must be 1 or 0.");
        }

        Trip trip(distance, time, peakChoice == 1);

        MiniRide mini;
        SedanRide sedan;
        PoolRide pool;

        // Runtime polymorphism through base-class pointers.
        Ride* rides[] = { &mini, &sedan, &pool };

        cout << "\n--------------- FARE COMPARISON ---------------\n";
        cout << left << setw(12) << "Ride"
             << right << setw(16) << "Base Fare"
             << setw(16) << "Final Fare" << '\n';
        cout << "-----------------------------------------------\n";

        cout << fixed << setprecision(2);

        for (const Ride* ride : rides) {
            cout << left << setw(12) << ride->rideName()
                 << right << setw(13) << "Rs. "
                 << setw(8) << ride->baseFare(trip)
                 << setw(13) << "Rs. "
                 << setw(8) << ride->fare(trip) << '\n';
        }

        cout << "-----------------------------------------------\n";
        cout << "Distance       : " << trip.getDistance() << " km\n";
        cout << "Travel time    : " << trip.getTravelTime() << " minutes\n";
        cout << "Peak hour      : " << (trip.isPeakHour() ? "Yes" : "No") << '\n';
        cout << "Surge multiplier: "
             << (trip.isPeakHour() ? "1.5x" : "Not applied") << '\n';
        cout << "\nNote: Pool fare includes a 20% sharing discount.\n";
        cout << "Minimum fares are applied after surge pricing.\n";
    }
    catch (const invalid_argument& error) {
        cerr << "\nInput error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
