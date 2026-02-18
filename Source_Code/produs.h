#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

class Produs
{
protected:
    string cod;
    string nume;
    double pret;
    int numar_stoc;
    static int index;
public:
    Produs();
    Produs(string, double, int);
    Produs(const Produs &);
    virtual ~Produs() {};
    inline string getCod() const
    {
        return cod;
    };
    inline double getPretBazaUnitate() const
    {
        return pret;
    };
    inline int getNumarStoc() const
    {
        return numar_stoc;
    }
    void setNumarStoc(int&);
    virtual double getPretTotalUnitate() const = 0;
    virtual void afisare(ostream&) const = 0;
};

class StockException:public exception
{
    string message;
public:
    StockException(int nr, string name)
    {
        message = "Nu putem avea " + to_string(nr) + " produse de tipul \"" + name + "\".\n";
    };
    const char* what() const noexcept
    {
        return message.c_str();
    };
};


