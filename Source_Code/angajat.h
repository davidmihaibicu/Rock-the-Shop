#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include <vector>
#include <memory>
#include "produs.h"
#include "disc.h"
#include "comand.h"

using namespace std;
using namespace std::chrono;

class Angajat{
protected:
    string id;
    string nume;
    string prenume;
    string CNP;
    year_month_day employ_date;
    static int indexEm;


    int yearExperience() const;
public:
    Angajat();
    Angajat(string, string, string, year_month_day);
    Angajat(const Angajat&);
    virtual ~Angajat() {};

    year_month_day getBirthdate() const;
    inline year_month_day getEmploydate() const
    {
        return employ_date;
    };
    int getAge(const year_month_day&) const;
    inline string getCod() const
    {
        return id;
    }
    inline string getNume() const
    {
        return nume + " " + prenume;
    }
    void setName(const string &);
    void setPrenume(const string &);
    virtual void afisare(ostream&) const = 0;
    virtual void afisare_raport(ostream&) const = 0;
    virtual double currentSalary(vector<shared_ptr<Produs>> &, vector<Comanda>&) const = 0;
};

bool checkCNP(const string&);

class CNPException:public exception
{
    string message;
public:
    CNPException(string cnp){
        message = cnp + " este un CNP invalid.\n";
    }
    const char* what() const noexcept override
    {
        return message.c_str();
    };
};

class nameException:public exception
{
    string message;
public:
    nameException(string name)
    {
        message = "\"" + name + "\" e prea lung sau prea scurt";
    };
    const char* what() const noexcept override
    {
        return message.c_str();
    }
};
