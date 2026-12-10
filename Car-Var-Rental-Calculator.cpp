#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <limits>

enum class VehicleType
{
    Car,
    Van
};

struct RentalRequest
{
    VehicleType type;
    int rentalDays;
};

class Vehicle
{
private:
    double dailyRate;

protected:
    explicit Vehicle(double rate) : dailyRate(rate)
    {
        if (rate <= 0.0)
        {
            throw std::invalid_argument("Daily rate must be positive.");
        }
    }

    double getDailyRate() const
    {
        return dailyRate;
    }

public:
    virtual double calculateCost(int days) const = 0;

    virtual std::string getName() const = 0;

    virtual ~Vehicle() = default;
};

class Car : public Vehicle
{
public:
    Car() : Vehicle(50.0) {}

    double calculateCost(int days) const override
    {
        if (days <= 0)
        {
            throw std::invalid_argument("Rental days must be positive.");
        }

        const double insurancePerDay = 5.0;
        return (getDailyRate() + insurancePerDay) * days;
    }

    std::string getName() const override
    {
        return "Car";
    }
};

class Van : public Vehicle
{
public:
    Van() : Vehicle(80.0) {}

    double calculateCost(int days) const override
    {
        if (days <= 0)
        {
            throw std::invalid_argument("Rental days must be positive.");
        }

        const double oneTimeCleaningFee = 15.0;
        return (getDailyRate() * days) + oneTimeCleaningFee;
    }

    std::string getName() const override
    {
        return "Van";
    }
};

std::unique_ptr<Vehicle> createVehicle(VehicleType type)
{
    if (type == VehicleType::Car)
    {
        return std::make_unique<Car>();
    }

    return std::make_unique<Van>();
}

double calculateRentalCostFP(const RentalRequest& request)
{
    if (request.rentalDays <= 0)
    {
        throw std::invalid_argument("Rental days must be positive.");
    }

    switch (request.type)
    {
        case VehicleType::Car:
        {
            const double dailyRate = 50.0;
            const double insurancePerDay = 5.0;
            return (dailyRate + insurancePerDay) * request.rentalDays;
        }

        case VehicleType::Van:
        {
            const double dailyRate = 80.0;
            const double oneTimeCleaningFee = 15.0;
            return (dailyRate * request.rentalDays) + oneTimeCleaningFee;
        }
    }

    throw std::invalid_argument("Unknown vehicle type.");
}

void runTests()
{
    
    Car car;
    Van van;

    assert(std::abs(car.calculateCost(3) - 165.0) < 0.001);
    assert(std::abs(van.calculateCost(3) - 255.0) < 0.001);
    
    const RentalRequest carRequest{VehicleType::Car, 3};
    const RentalRequest vanRequest{VehicleType::Van, 3};

    assert(std::abs(calculateRentalCostFP(carRequest) - 165.0) < 0.001);
    assert(std::abs(calculateRentalCostFP(vanRequest) - 255.0) < 0.001);

    assert(std::abs(
        car.calculateCost(carRequest.rentalDays) -
        calculateRentalCostFP(carRequest)
    ) < 0.001);

    assert(std::abs(
        van.calculateCost(vanRequest.rentalDays) -
        calculateRentalCostFP(vanRequest)
    ) < 0.001);

    std::cout << "Automated checks passed.\n";
}

int main()
{
    try
    {
        runTests();

        std::cout << "\n====================================\n";
        std::cout << "     VEHICLE RENTAL COST CALCULATOR\n";
        std::cout << "====================================\n";

        std::cout << "\nChoose a vehicle:\n";
        std::cout << "C - Car ($50/day + $5 insurance/day)\n";
        std::cout << "V - Van ($80/day + $15 cleaning fee)\n";
        std::cout << "Enter choice (C/V): ";

        char choice;
        std::cin >> choice;

        if (!std::cin)
        {
            throw std::runtime_error("Invalid input. Please enter C or V.");
        }

        VehicleType selectedType;

        if (choice == 'C' || choice == 'c')
        {
            selectedType = VehicleType::Car;
        }
        else if (choice == 'V' || choice == 'v')
        {
            selectedType = VehicleType::Van;
        }
        else
        {
            throw std::invalid_argument("Invalid vehicle choice. Enter C or V.");
        }

        std::cout << "Enter number of rental days: ";

        int days;
        std::cin >> days;

        if (!std::cin || days <= 0)
        {
            throw std::invalid_argument(
                "Invalid rental period. Enter a positive whole number."
            );
        }


        const RentalRequest request{selectedType, days};

        std::unique_ptr<Vehicle> vehicle = createVehicle(selectedType);
        const double oopCost = vehicle->calculateCost(days);

        const double fpCost = calculateRentalCostFP(request);

        std::cout << std::fixed << std::setprecision(2);

        std::cout << "\n------------- RESULTS --------------\n";
        std::cout << "Vehicle: " << vehicle->getName() << '\n';
        std::cout << "Rental days: " << days << "\n\n";

        std::cout << "OOP rental cost: $" << oopCost << '\n';
        std::cout << "FP rental cost:  $" << fpCost << '\n';

        if (std::abs(oopCost - fpCost) < 0.001)
        {
            std::cout << "\nVerification: Both implementations agree.\n";
        }
        else
        {
            std::cout << "\nVerification: Results do not match.\n";
        }

        std::cout << "------------------------------------\n";
        std::cout << "Thank you for using the calculator.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << "\nError: " << error.what() << '\n';
        return 1;
    }

    return 0;
}