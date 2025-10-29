#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Shape {
public:
    virtual ~Shape() {}

    virtual void Show() const = 0;
    virtual void Save(ofstream& out) const = 0;
    virtual void Load(ifstream& in) = 0;
    virtual string GetType() const = 0;
};


class Square : public Shape {
private:
    double x, y;
    double side;

public:
    Square(double x = 0, double y = 0, double side = 0)
        : x(x), y(y), side(side) {
    }

    void Show() const override {
        cout << "square: top-left corner (" << x << ", " << y
            << "), side = " << side << endl;
    }

    void Save(ofstream& out) const override {
        out << GetType() << " " << x << " " << y << " " << side << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> side;
    }

    string GetType() const override { return "Square"; }
};


class Rectangle : public Shape {
private:
    double x, y;
    double width, height;

public:
    Rectangle(double x = 0, double y = 0, double width = 0, double height = 0)
        : x(x), y(y), width(width), height(height) {
    }

    void Show() const override {
        cout << "rectangle: top-left corner (" << x << ", " << y
            << "), width = " << width << ", height = " << height << endl;
    }

    void Save(ofstream& out) const override {
        out << GetType() << " " << x << " " << y << " " << width << " " << height << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> width >> height;
    }

    string GetType() const override { return "Rectangle"; }
};


class Circle : public Shape {
private:
    double cx, cy;
    double r;

public:
    Circle(double cx = 0, double cy = 0, double r = 0)
        : cx(cx), cy(cy), r(r) {
    }

    void Show() const override {
        cout << "circle: center (" << cx << ", " << cy << "), radius = " << r << endl;
    }

    void Save(ofstream& out) const override {
        out << GetType() << " " << cx << " " << cy << " " << r << endl;
    }

    void Load(ifstream& in) override {
        in >> cx >> cy >> r;
    }

    string GetType() const override { return "Circle"; }
};


int main() {

    const int N = 3;
    Shape* shapes[N];

    shapes[0] = new Square(0, 0, 5);
    shapes[1] = new Rectangle(2, 3, 6, 4);
    shapes[2] = new Circle(5, 5, 3);


    ofstream out("shapes.txt");
    if (!out) {
        cerr << "error\n";
        return 1;
    }

    for (int i = 0; i < N; i++)
        shapes[i]->Save(out);

    out.close();


    for (int i = 0; i < N; i++)
        delete shapes[i];


    ifstream in("shapes.txt");
    if (!in) {
        cerr << "error\n";
        return 1;
    }

    Shape* loaded[N];
    string type;
    int count = 0;

    while (in >> type && count < N) {
        Shape* s = nullptr;

        if (type == "Square") s = new Square();
        else if (type == "Rectangle") s = new Rectangle();
        else if (type == "Circle") s = new Circle();
        else continue;

        s->Load(in);
        loaded[count++] = s;
    }
    in.close();


    cout << "\nloaded shapes from file:\n";
    for (int i = 0; i < count; i++) {
        loaded[i]->Show();
        delete loaded[i];
    }

    return 0;
}
