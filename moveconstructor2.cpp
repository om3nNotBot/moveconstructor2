#include <iostream>
#include <cstring>
#include <cassert>
using namespace std;

class Airplane {
    int _id;
    char* _model;
    char* _color;
    double _engine;
    int _capacity;

public:
    static int staticId;
    static int MAXCOUNT;

    Airplane(const char* model, const char* color, double engine, int capacity)
        : _engine(engine), _capacity(capacity)
    {
        assert(model && color);
        assert(capacity > 0);

        _id = ++staticId;

        _model = new char[strlen(model) + 1];
        strcpy(_model, model);

        _color = new char[strlen(color) + 1];
        strcpy(_color, color);
    }

    int getId() const { return _id; }
    int getCapacity() const { return _capacity; }
    const char* getColor() const { return _color; }

    void print() {
        cout << "ID: " << _id << endl;
        cout << "Model: " << _model << endl;
        cout << "Color: " << _color << endl;
        cout << "Engine: " << _engine << endl;
        cout << "Capacity: " << _capacity << endl;
        cout << "------------------\n";
    }

    ~Airplane() {
        delete[] _model;
        delete[] _color;
    }
};

int Airplane::staticId = 0;
int Airplane::MAXCOUNT = 100;

class Garage {
private:
    Airplane** airplanes;
    size_t _count;
    char* _name;
    char* _address;

public:
    Garage(const char* name, const char* address)
        : _count(0)
    {
        assert(name && address);

        airplanes = new Airplane * [Airplane::MAXCOUNT];

        _name = new char[strlen(name) + 1];
        strcpy(_name, name);

        _address = new char[strlen(address) + 1];
        strcpy(_address, address);
    }

    void addAirplane(Airplane* a) {
        assert(a);
        assert(_count < Airplane::MAXCOUNT);

        airplanes[_count++] = a;
    }

    Airplane* getAirplaneById(int id) {
        for (size_t i = 0; i < _count; i++)
            if (airplanes[i]->getId() == id)
                return airplanes[i];
        return nullptr;
    }

    Airplane** getAirplanesCapacityGreaterThan(int cap) {
        Airplane** result = new Airplane * [_count];
        int idx = 0;

        for (size_t i = 0; i < _count; i++)
            if (airplanes[i]->getCapacity() > cap)
                result[idx++] = airplanes[i];

        return result;
    }

    Airplane** getAirplanesByColor(const char* color) {
        assert(color);

        Airplane** result = new Airplane * [_count];
        int idx = 0;

        for (size_t i = 0; i < _count; i++)
            if (strcmp(airplanes[i]->getColor(), color) == 0)
                result[idx++] = airplanes[i];

        return result;
    }

    void print() {
        cout << "Garage: " << _name << endl;
        cout << "Address: " << _address << endl;
        cout << "Count: " << _count << endl;

        for (size_t i = 0; i < _count; i++)
            airplanes[i]->print();
    }

    ~Garage() {
        for (size_t i = 0; i < _count; i++)
            delete airplanes[i];

        delete[] airplanes;
        delete[] _name;
        delete[] _address;
    }
};

int main() {
    Garage g("Main Garage", "Baku");

    g.addAirplane(new Airplane("Boeing 747", "White", 4.0, 400));
    g.addAirplane(new Airplane("Airbus A320", "Blue", 2.0, 180));
    g.addAirplane(new Airplane("Boeing 777", "White", 3.5, 300));

    g.print();

    cout << "\nFind by ID:\n";
    Airplane* a = g.getAirplaneById(2);
    if (a) a->print();

    return 0;
}