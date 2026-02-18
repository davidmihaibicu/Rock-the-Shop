#include "angajat.h"
#include "comand.h"


class Operator_Comenzi:public Angajat
{
    vector<Comanda> comenzi;
    vector<string> processed_comands;
public:
    Operator_Comenzi();
    Operator_Comenzi(string, string, string, year_month_day, string);
    Operator_Comenzi(const Operator_Comenzi&);
    ~Operator_Comenzi() {};

    void afisare(ostream &) const override;
    void afisare_raport(ostream&) const override;
    double currentSalary(vector<shared_ptr<Produs>> &, vector<Comanda> &) const override;
    inline bool is_full() const
    {
        return comenzi.size() == 3;
    }
    inline int nrComands() const
    {
        return comenzi.size();
    }
    inline int getTotalProcessingTime() const
    {
        int total = 0;
        for(const auto& comanda : comenzi)
        {
            total += comanda.getDuration().count();
        }
        return total;
    }
    inline vector<Comanda> getCurrentCommands() const
    {
        return comenzi;
    }
    inline vector<string> getProcessedCommands() const
    {
        return processed_comands;
    }
    void addComand(const Comanda&);
    void removeComand(const Comanda&);
    bool findComand(const Comanda&) const;
    bool findDoneCommand(const string&) const;
    void addProcessedComand(const string&);

    friend istream& operator>>(istream&, Operator_Comenzi&);
};

bool fullOperators(const vector<shared_ptr<Operator_Comenzi>> &);
