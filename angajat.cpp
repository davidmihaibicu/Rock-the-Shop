#include <sstream>
#include "angajat.h"

using namespace std;
using namespace std::chrono;

int Angajat::indexEm = 0;

year_month_day Angajat::getBirthdate() const
{
    int s = CNP[0] - '0';
    int an = stoi(string(CNP, 1, 2));
    int luna = stoi(string(CNP, 3, 2));
    int zi = stoi(string(CNP,  5, 2));

    if(s == 1 || s == 2)
        an += 1900;
    if(s == 3 || s == 4)
        an += 1800;
    if(s == 5 || s == 6)
        an += 2000;
    if(s == 7 || s == 8)
    {
        if(an > 20)
            an += 1900;
        else
            an += 2000;
    }

    return year_month_day(year(an), month(luna), day(zi));
}

int Angajat::yearExperience() const
{
    year_month_day now(floor<days>(system_clock::now()));
    int xp = static_cast<int>(now.year()) - static_cast<int>(employ_date.year());
    if(static_cast<unsigned>(now.month()) < static_cast<unsigned>(employ_date.month()))
        xp = xp - 1;
    return xp;
}

bool checkCNP(const string & cnp)
{
    int c = cnp[12] - '0', s = 0;
    const string constanta("279146358279");
    for(int i = 0; i < 12; i ++)
        s += ((cnp[i] - '0') * (constanta[i] - '0'));
    s %= 11;

    return (s < 10 && s == c) || (s == 10 && c == 1);
}

Angajat::Angajat()
{
    indexEm ++;
    id = "angajat_" + to_string(indexEm);
    nume = "000";
    prenume = "000";
    CNP = "0000000000000";
}

Angajat::Angajat(string fname, string lname, string cnp, year_month_day date):nume(fname),prenume(lname),CNP(cnp),employ_date(date)
{
    indexEm ++;
    id = "angajat_" + to_string(indexEm);
    if(nume.size() > 30 || nume.size() < 3)
        throw nameException(nume);
    if(prenume.size() > 30 || prenume.size() < 3)
        throw nameException(prenume);
    if(!checkCNP(CNP))
        throw CNPException(CNP);
}

Angajat::Angajat(const Angajat &employee):Angajat(employee.nume, employee.prenume, employee.CNP, employee.employ_date){};

void Angajat::setName(const string &name)
{
    if(name.size() < 3 || name.size() > 30)
        throw nameException(name);
    nume = name;
}

void Angajat::setPrenume(const string &name)
{
    if(name.size() < 3 || name.size() > 30)
        throw nameException(name);
    prenume = name;
}

int Angajat::getAge(const year_month_day &ymd) const
{
    year_month_day birthday = getBirthdate();
    int age = static_cast<int>(ymd.year()) - static_cast<int>(birthday.year());
    if(static_cast<unsigned>(ymd.month()) < static_cast<unsigned>(birthday.month()) ||
        (ymd.month() == birthday.month() &&
        static_cast<unsigned>(ymd.day()) < static_cast<unsigned>(birthday.day())))
        age --;
    return age;
}
