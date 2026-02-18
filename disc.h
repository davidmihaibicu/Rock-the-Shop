#pragma once
#include "produs.h"
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono;

class Disc:public Produs{
    protected:
    string casa;
    string trupa;
    string nume_album;
    year_month_day date_release;
    string tip; //CD/Vinil
public:
    Disc();
    Disc(string, double, int, string, string, string, year_month_day, string);
    Disc(const Disc&);
    ~Disc() {};
    double getPretTotalUnitate() const override
    {
        return pret + 5;
    };
    void afisare(ostream&) const override;

    friend istream& operator>>(istream&, Disc&);
};

class TypeException: public exception
{
    string message;
public:
    TypeException(string tip)
    {
        message = tip + " nu este CD sau Vinil.\n";
    }
    const char* what() const noexcept override{
        return message.c_str();
    }
};

year_month_day convert(string&);
