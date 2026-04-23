#include "yarn.h"

// default constructor
YarnSkein::YarnSkein()
{
    weight = MEDIUM;
    fibers = nullptr;
    fiberCount = 0;
    length = 0;
    needleSize = 0;
    hookSize = 0;
}

// constructor with parameters
YarnSkein::YarnSkein(std::string weight, std::string fiber, double length, double needleSize, double hookSize)
{
    fibers = nullptr;
    fiberCount = 0;

    setWeight(weight);
    setLength(length);
    setNeedleSize(needleSize);
    setHookSize(hookSize);

    // convert fiber string to uppercase for matching
    std::string temp = fiber;
    std::transform(temp.begin(), temp.end(), temp.begin(), ::toupper);

    // parse fiber list
    size_t pos = 0;
    while ((pos = temp.find(',')) != std::string::npos)
    {
        setFiber(temp.substr(0, pos)); // add each fiber
        temp.erase(0, pos + 1);        // remove processed part
    }
    setFiber(temp); // add last fiber
}

// getter functions
YarnSkein::weightType YarnSkein::getWeight() const
{
    return weight;
}

YarnSkein::fiberType* YarnSkein::getFiber() const
{
    return fibers;
}

int YarnSkein::getFiberCount() const
{
    return fiberCount;
}

double YarnSkein::getLength() const
{
    return length;
}

double YarnSkein::getNeedleSize() const
{
    return needleSize;
}

double YarnSkein::getHookSize() const
{
    return hookSize;
}

// set weight using map validation
void YarnSkein::setWeight(std::string w)
{
    std::transform(w.begin(), w.end(), w.begin(), ::toupper);

    if (!strToWeight.count(w))
    {
        throw std::invalid_argument(w + " is not a valid weight!");
    }

    weight = strToWeight.at(w);
}

// validate length
void YarnSkein::setLength(double l)
{
    if (l < 0)
    {
        throw std::invalid_argument("Invalid length!");
    }
    length = l;
}

// validate needle size
void YarnSkein::setNeedleSize(double n)
{
    if (n < 0)
    {
        throw std::invalid_argument("Invalid needle size!");
    }
    needleSize = n;
}

// validate hook size
void YarnSkein::setHookSize(double h)
{
    if (h < 0)
    {
        throw std::invalid_argument("Invalid hook size!");
    }
    hookSize = h;
}

// add a fiber to dynamic array
void YarnSkein::setFiber(std::string f)
{
    // check if fiber is valid
    if (!strToFiber.count(f))
    {
        throw std::invalid_argument(f + " is not a valid fiber!");
    }

    // create new array with +1 size
    fiberType* newArr = new fiberType[fiberCount + 1];

    // copy old data
    for (int i = 0; i < fiberCount; i++)
    {
        newArr[i] = fibers[i];
    }

    // add new fiber
    newArr[fiberCount] = strToFiber.at(f);

    // delete old array
    delete[] fibers;

    // update pointer and count
    fibers = newArr;
    fiberCount++;
}

// convert object to string
std::string YarnSkein::toString() const
{
    std::string out;

    out = "Weight: " + weightToStr.at(weight) + " Fiber: ";

    // loop through fibers
    for (int i = 0; i < fiberCount; i++)
    {
        out += fiberToStr.at(fibers[i]);

        if (i < fiberCount - 1)
        {
            out += ", ";
        }
    }

    out += " Length: " + std::to_string(length);
    out += " Needle: " + std::to_string(needleSize);
    out += " Hook: " + std::to_string(hookSize);

    return out;
}

// overload << operator
std::ostream &operator<<(std::ostream &out, const YarnSkein &y)
{
    out << y.toString();
    return out;
}

// weight enum - string
const std::map<YarnSkein::weightType, std::string> YarnSkein::weightToStr =
{
    {LACE, "Lace"},
    {SUPERFINE, "Super Fine"},
    {FINE, "Fine"},
    {LIGHT, "Light"},
    {MEDIUM, "Medium"},
    {BULKY, "Bulky"},
    {SUPERBULKY, "Super Bulky"},
    {JUMBO, "Jumbo"}
};

// string -> weight enum (uppercase keys)
const std::map<std::string, YarnSkein::weightType> YarnSkein::strToWeight =
{
    {"LACE", LACE},
    {"SUPERFINE", SUPERFINE},
    {"FINE", FINE},
    {"LIGHT", LIGHT},
    {"MEDIUM", MEDIUM},
    {"BULKY", BULKY},
    {"SUPERBULKY", SUPERBULKY},
    {"JUMBO", JUMBO}
};

// fiber enum - string
const std::map<YarnSkein::fiberType, std::string> YarnSkein::fiberToStr =
{
    {WOOL, "Wool"},
    {ACRYLIC, "Acrylic"},
    {COTTON, "Cotton"},
    {BAMBOO, "Bamboo"},
    {SILK, "Silk"}
};

// string - fiber enum (uppercase keys)
const std::map<std::string, YarnSkein::fiberType> YarnSkein::strToFiber =
{
    {"WOOL", WOOL},
    {"ACRYLIC", ACRYLIC},
    {"COTTON", COTTON},
    {"BAMBOO", BAMBOO},
    {"SILK", SILK}
};