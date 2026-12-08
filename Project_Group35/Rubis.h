/* Rubis.h - a reward worth 1 to 4 rubies */

#ifndef RUBIS_H
#define RUBIS_H

#include <iostream>

class Rubis {
    friend class RubisDeck;
public:
    operator int() const;
private:
    int value; // number of rubies (1-4)
    explicit Rubis(int);
};

std::ostream& operator<<(std::ostream&, const Rubis&);

#endif
