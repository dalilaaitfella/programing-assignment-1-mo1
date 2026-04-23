#ifndef YARN_H
#define YARN_H

#include <string>
#include <iostream>
#include <map>
#include <algorithm>
#include <stdexcept>

class YarnSkein
{
public:
    // enum for yarn weight types
    enum weightType
    {
        LACE,
        SUPERFINE,
        FINE,
        LIGHT,
        MEDIUM,
        BULKY,
        SUPERBULKY,
        JUMBO
    };

    // enum for fiber types
    enum fiberType
    {
        WOOL,
        ACRYLIC,
        COTTON,
        BAMBOO,
        SILK
    };

    // constructors
    YarnSkein();
    YarnSkein(std::string weight, std::string fiber, double length, double needleSize, double hookSize);

    // getters
    weightType getWeight() const;
    fiberType* getFiber() const;
    int getFiberCount() const;
    double getLength() const;
    double getNeedleSize() const;
    double getHookSize() const;

    // setters
    void setWeight(std::string);
    void setLength(double);
    void setNeedleSize(double);
    void setHookSize(double);

    // convert object to string
    std::string toString() const;

    // overload << operator
    friend std::ostream &operator<<(std::ostream &, const YarnSkein &);

    // maps for weight conversion
    const static std::map<weightType, std::string> weightToStr;
    const static std::map<std::string, weightType> strToWeight;

    // maps for fiber conversion
    const static std::map<fiberType, std::string> fiberToStr;
    const static std::map<std::string, fiberType> strToFiber;

private:
    weightType weight;      // yarn weight
    fiberType* fibers;      // dynamic array of fibers
    int fiberCount;         // number of fibers
    double length;          // yarn length
    double needleSize;      // needle size
    double hookSize;        // hook size

    // private function to add fiber (used during parsing)
    void setFiber(std::string);
};

#endif