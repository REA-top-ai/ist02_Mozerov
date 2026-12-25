#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Transport {
public:
    Transport(string model, int speed) : model_(std::move(model)), speed_(speed), fuel_(100) {}

    virtual ~Transport() = default;

    virtual void move() {
        fuel_ -= 10;
        cout << model_ << " едет со скоростью " << speed_ << " км/ч" << endl;
    }

    void refuel() {
        fuel_ = 100;
        cout << model_ << " заправлен" << endl;
    }

    string getModel() const { return model_; }
    int getFuel() const { return fuel_; }

private:
    string model_;
    int speed_;
    int fuel_;
};

class Car : public Transport {
public:
    Car(string model, int speed) : Transport(std::move(model), speed) {}

    void move() override {
        Transport::move();
        cout << getModel() << " сигналит: БИП-БИП" << endl;
    }
};

class Ship : public Transport {
public:
    Ship(string model, int speed) : Transport(std::move(model), speed) {}

    void move() override {
        Transport::move();
        cout << getModel() << " гудит: УУУ-УУУ" << endl;
    }
};

void testDrive(Transport& t) {
    t.move();
    cout << "Топлива осталось: " << t.getFuel() << endl;
}

int main() {
    vector<Transport*> garage;

    garage.push_back(new Car("Жигули", 90));
    garage.push_back(new Ship("Аврора", 40));

    for (Transport* t : garage) {
        t->move();
        t->refuel();
        cout << "Топлива: " << t->getFuel() << endl << endl;
    }

    testDrive(*garage[0]);

    for (Transport* t : garage) {
        delete t;
    }
    garage.clear();

    return 0;
}
