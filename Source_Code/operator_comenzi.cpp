#include "operator_comenzi.h"

Operator_Comenzi::Operator_Comenzi()
{
    indexEm ++;
    id = "operator_" + to_string(indexEm);
    nume = "000";
    prenume = "000";
    CNP = "0000000000000";
    employ_date = year_month_day(floor<days>(system_clock::now()));
}

Operator_Comenzi::Operator_Comenzi(string fname, string lname, string cnp, year_month_day date, string operid):Angajat(fname,lname,cnp,date)
{
    id = operid;
};

Operator_Comenzi::Operator_Comenzi(const Operator_Comenzi &operatorC):Operator_Comenzi(operatorC.nume,operatorC.prenume,operatorC.CNP,operatorC.employ_date, operatorC.id) {};

double Operator_Comenzi::currentSalary(vector<shared_ptr<Produs>> &stoc, vector<Comanda> &commands) const
{
    double totalcost = 0;
    for(auto i : processed_comands)
        for(auto j : commands)
            if(i == j.getID())
                totalcost += j.getPretTotal(stoc);
    year_month_day now(floor<days>(system_clock::now()));
    return 3500 + 100 * yearExperience() + static_cast<int>(now.month() == getBirthdate().month()) * 100 + totalcost * 0.05;
}

void Operator_Comenzi::afisare(ostream &dev) const
{
    dev << "ID: " << id << endl;
    dev << "Nume complet: " << nume << " " << prenume << endl;
    dev << "CNP: " << CNP << endl;
    dev << "Data Angajarii: " << employ_date << endl;
    if(comenzi.size() == 0)
        dev << "Nu are comenzi de procesat in acest moment." << endl;
    else
    {
        dev << "Are " << comenzi.size() << " comenzi de procesat:" << endl;
        for(auto i : comenzi)
            dev << "\t - " << i.getID() << endl;
    }
}

void Operator_Comenzi::afisare_raport(ostream &dev) const
{
    dev << id << ',' << nume << ',' << prenume << ',' << CNP << ',' << employ_date << ',';
    int i;
    for(i = 0; i < processed_comands.size() - 1; i ++)
        dev << processed_comands[i] << ',';
    dev << processed_comands[i];

}

void Operator_Comenzi::addComand(const Comanda &comand)
{
    if(is_full() == false)
        comenzi.push_back(comand);
}

void Operator_Comenzi::removeComand(const Comanda &comand)
{
    if(findComand(comand))
    {
        auto iter = remove(comenzi.begin(), comenzi.end(), comand);
        comenzi.erase(iter, comenzi.end());
    }
}

bool Operator_Comenzi::findComand(const Comanda &comand) const
{
    for(auto i : comenzi)
        if(i == comand)
            return true;
    return false;
}

bool Operator_Comenzi::findDoneCommand(const string &comand_id) const
{
    for(auto i : processed_comands)
        if(i == comand_id)
            return true;
    return false;
}

void Operator_Comenzi::addProcessedComand(const string &comand_id)
{
    processed_comands.push_back(comand_id);
}

istream& operator>>(istream &dev, Operator_Comenzi &oper)
{
    dev >> oper.nume;
    if(oper.nume.size() > 30 || oper.nume.size() < 3)
        throw nameException(oper.nume);
    dev >> oper.prenume;
    if(oper.prenume.size() > 30 || oper.prenume.size() < 3)
        throw nameException(oper.prenume);
    dev >> oper.CNP;
    if(!checkCNP(oper.CNP))
        throw CNPException(oper.CNP);
    string date;
    dev >> date;
    oper.employ_date = convert(date);
    dev >> oper.id;
    return dev;
}

bool fullOperators(const vector<shared_ptr<Operator_Comenzi>> &operators)
{
    for(auto i : operators)
        if(i->is_full() == false)
            return false;
    return true;
}

