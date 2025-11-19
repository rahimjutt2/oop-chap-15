#include <iostream>
using namespace std;

// =======================
// Base Class: Position
// =======================
class Position {
protected:
    float x_coord;
    float y_coord;

public:
    Position() {
        x_coord = 0;
        y_coord = 0;
    }

    Position(float x, float y) {
        x_coord = x;
        y_coord = y;
    }

    // Accessors (Getters)
    float getX() const { return x_coord; }
    float getY() const { return y_coord; }

    // Mutators (Setters)
    virtual void setX(float x) { x_coord = x; }
    virtual void setY(float y) { y_coord = y; }
};


// ===========================================
// Derived Class: Restricted_Position (2D)
// Restricts point to 1st quadrant
// and within maximum limits
// ===========================================
class Restricted_Position : public Position {
protected:
    float maximum_x;
    float maximum_y;

public:
    Restricted_Position(float maxX, float maxY) {
        maximum_x = maxX;
        maximum_y = maxY;
        x_coord = 0;
        y_coord = 0;
    }

    // Override setters to restrict values
    void setX(float x) override {
        if (x < 0) x_coord = 0;
        else if (x > maximum_x) x_coord = maximum_x;
        else x_coord = x;
    }

    void setY(float y) override {
        if (y < 0) y_coord = 0;
        else if (y > maximum_y) y_coord = maximum_y;
        else y_coord = y;
    }

    // Accessors for max limits
    float getMaxX() const { return maximum_x; }
    float getMaxY() const { return maximum_y; }
};


// =================================================
// Derived Class: Restricted_3D_Position (3D bounded)
// Extends Restricted_Position and adds Z restrictions
// =================================================
class Restricted_3D_Position : public Restricted_Position {
private:
    float z_coord;
    float maximum_z;

public:
    Restricted_3D_Position(float maxX, float maxY, float maxZ)
        : Restricted_Position(maxX, maxY) 
    {
        maximum_z = maxZ;
        z_coord = 0;
    }

    // Setter with restriction
    void setZ(float z) {
        if (z < 0) z_coord = 0;
        else if (z > maximum_z) z_coord = maximum_z;
        else z_coord = z;
    }

    // Getter
    float getZ() const { return z_coord; }

    float getMaxZ() const { return maximum_z; }
};


// =======================
// Demonstration Program
// =======================
int main() {

    // Create object with maximum ranges: x<=100, y<=100, z<=50
    Restricted_3D_Position point(100, 100, 50);

    // Try setting values
    point.setX(120);   // greater than max → will be limited
    point.setY(-10);   // negative → becomes 0
    point.setZ(30);    // valid
    point.setZ(100);   // greater than max → will be limited

    // Display output
    cout << "Restricted 3D Point Position: " << endl;
    cout << "X = " << point.getX() << endl;
    cout << "Y = " << point.getY() << endl;
    cout << "Z = " << point.getZ() << endl;

    return 0;
}
