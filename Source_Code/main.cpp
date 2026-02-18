#include <iostream>
#include <fstream>
#include <memory>
#include <sstream>
#include <vector>
#include <chrono>
#include <string>
#include <queue>
#include <thread>

#include "comand.h"
#include "cloth.h"
#include "disc.h"
#include "disc_vintage.h"
#include "manager.h"
#include "asistent.h"
#include "operator_comenzi.h"

using namespace std;
using namespace std::chrono;
using namespace std::this_thread;

vector<string> divide(string line)
{
    stringstream ss(line);
    vector<string> total;
    string element;

    while(getline(ss, element, ','))
        total.push_back(element);
    return total;
}

template <typename T>
bool findIt(const vector<shared_ptr<T>> &elements, const string &id)
{
    for(auto i : elements)
        if(i->getCod() == id)
            return true;
    return false;
}

int badStock(const vector<shared_ptr<Produs>> &stock)
{
    int count_cloth = 0;
    int count_disc = 0;
    int count_vintage = 0;
    for_each(stock.begin(), stock.end(),[&](auto i)
    {
        if(i->getCod().find("cloth") != string::npos)
            count_cloth += i->getNumarStoc();
        if(i->getCod().find("disc") != string::npos)
            count_disc += i->getNumarStoc();
        if(i->getCod().find("vintage") != string::npos)
            count_vintage += i->getNumarStoc();
    });
    /*
    dacă vreo numaratoare nu arata corespunzator pentru tipul respectiv de produs, se va returna un cod de eroare:
    1->haine - 1
    2->discuri - 2
    3->discuri_vintage - 3
    orice combinatie va fi reprezentata prin concatenarea crescatoare a acestor coduri:
    de exemplu: 1 & 2 -> 12
    */
    if(count_cloth < 2 && count_disc < 2 && count_vintage < 2)
        return 123;
    if(count_cloth < 2 && count_disc < 2 && count_vintage >= 2)
        return 12;
    if(count_cloth < 2 && count_disc >= 2 && count_vintage < 2)
        return 13;
    if(count_cloth >= 2 && count_disc < 2 && count_vintage < 2)
        return 23;
    if(count_cloth < 2)
        return 1;
    if(count_disc < 2)
        return 2;
    if(count_vintage < 2)
        return 3;

    return 0;

}

int badEmployersList(const vector<shared_ptr<Angajat>> &employers)
{
    int count_mang = 0;
    int count_asis = 0;
    int count_oper = 0;
    for_each(employers.begin(), employers.end(),[&](auto i)
    {
        if(i->getCod().find("manager") != string::npos)
            count_mang ++;
        if(i->getCod().find("asistent") != string::npos)
            count_asis ++;
        if(i->getCod().find("operator") != string::npos)
            count_oper ++;
    });
    /*
    dacă vreo numaratoare nu arata corespunzator pentru tipul respectiv de produs, se va returna un cod de eroare:
    1->manager - 1
    2->asistent - 2
    3->operator_comenzi - 3
    orice combinatie va fi reprezentata prin concatenarea crescatoare a acestor coduri:
    de exemplu: 1 & 2 -> 12
    */
    if(count_mang < 1 && count_asis < 1 && count_oper < 3)
        return 123;
    if(count_mang < 1 && count_asis < 1 && count_oper >= 3)
        return 12;
    if(count_mang < 1 && count_asis >= 1 && count_oper < 3)
        return 13;
    if(count_mang >= 1 && count_asis < 1 && count_oper < 3)
        return 23;
    if(count_mang < 1)
        return 1;
    if(count_asis < 1)
        return 2;
    if(count_oper < 3)
        return 3;

    return 0;
}

bool findOperator(const string &nume, const vector<pair<string,Comanda>> &top)
{
    for(auto i : top)
        if(i.first == nume)
            return true;
    return false;
}

int main()
{
    //Configuram magazinul

    //Configuram stocul
    vector<shared_ptr<Produs>> stock;
    stock.push_back(shared_ptr<Produs>(new Cloth("Geaca denim", 150, 30, "Dsquared2", "negru")));
    stock.push_back(shared_ptr<Produs>(new Disc_Vintage("Vinil original 1977", 300, 10, "Cleveland International Records", "Meat Loaf", "Bat Out of Hell", year_month_day(year(1977), month(10), day(21)), "Vinil", 1, 5)));
    stock.push_back(shared_ptr<Produs>(new Disc("CD remastered 2021 Purpendicular", 99.99, 50, "RCA","Deep Purple", "Purpendicular", year_month_day(year(1996),month(2),day(5)), "CD")));
    stock.push_back(shared_ptr<Produs>(new Disc_Vintage("Vinil original 1986", 260.50, 15, "EMI", "Iron Maiden", "Somewhere in Time", year_month_day(year(1986),month(9),day(29)),"Vinil", 0, 3.5)));
    stock.push_back(shared_ptr<Produs>(new Cloth("Tricou Fire Of Unknown Origin", 80, 25, "HYRAW", "negru")));
    stock.push_back(shared_ptr<Produs>(new Disc("CD remastered 2021 Renegade", 125, 30, "Vertigo","Thin Lizzy", "Renegade", year_month_day(year(1981), month(11), day(15)),"CD")));


    //Configuram angajati
    vector<shared_ptr<Angajat>> employers;
    employers.push_back(shared_ptr<Angajat>(new Manager("Cosma", "Ioana", "2950714256780", year_month_day(year(2010), month(10), day(20)))));
    employers.push_back(shared_ptr<Angajat>(new Asistent("Zodie", "Marian", "1930528012348", year_month_day(year(2010), month(11), day(5)))));
    employers.push_back(shared_ptr<Angajat>(new Operator_Comenzi("Primavarus", "Nicola", "6040805123458", year_month_day(year(2023), month(6), day(25)), "operator_3")));
    employers.push_back(shared_ptr<Angajat>(new Operator_Comenzi("Ivanov", "Dmitri", "7850615406785", year_month_day(year(2013), month(5), day(29)), "operator_4")));
    employers.push_back(shared_ptr<Angajat>(new Operator_Comenzi("Krasniqi", "Elda", "8900115411231", year_month_day(year(2012), month(2), day(29)), "operator_5")));

    vector<Comanda> processed_comands;
    vector<Comanda> failed_commands; //comenzi valide ce nu au putut fi procesate din cauza stocului insuficient
    //meniul
    while(1)
    {
        vector<shared_ptr<Operator_Comenzi>> operators;
        // Extragem operatorii
        for(auto i : employers)
            if(i->getCod().find("operator") != string::npos)
                operators.push_back(dynamic_pointer_cast<Operator_Comenzi>(i));

        system("cls");
        int choice;
        cout << "Ce doriti sa faceti:" << endl;
        cout << "\t1. Gestionare stoc" << endl;
        cout << "\t2. Gestionare angajati" << endl;
        cout << "\t3. Procesare comenzi" << endl;
        cout << "\t4. Raportari" << endl;
        cout << "\t5. Iesire" << endl;
        cout << "Aleg optiunea ";
        cin >> choice;

        switch(choice)
        {
        case 1: //Gestiune stoc
        {
            system("cls");
            //verificam daca stocul este ok
            if(badStock(stock) != 0)
            {
                cout << "Stoc deficitar: ";
                switch(badStock(stock))
                {
                case 1:
                {
                    cout << "articole vestimentare insuficiente" << endl;
                    break;
                }
                case 2:
                {
                    cout << "discuri insuficiente" << endl;
                    break;
                }
                case 3:
                {
                    cout << "discuri insuficiente" << endl;
                    break;
                }
                case 12:
                {
                    cout << "articole vestimentare si discuri insuficiente" << endl;
                    break;
                }
                case 13:
                {
                    cout << "articole vestimentare si discuri vintage insuficiente" << endl;
                    break;
                }
                case 23:
                {
                    cout << "discuri vintage si non-vintage insuficiente" << endl;
                    break;
                }
                case 123:
                {
                    cout << "stoc complet deficitar" << endl;
                    break;
                }
                }
                return 0;
            }

            //analizam toate operatiile posibile cu stocul
            int option;
            cout << "Ce doriti sa faceti in stoc:" << endl;
            cout << "\t1. Adaugare produs" << endl;
            cout << "\t2. Stergere produs" << endl;
            cout << "\t3. Modificare produs" << endl;
            cout << "\t4. Afisare produs" << endl;
            cout << "\t5. Afisarea tuturor produselor" << endl;
            cout << "\t6. Iesire" << endl;
            cout << "Optiunea ";
            cin >> option;

            system("cls");
            switch(option)
            {
            case 1: //Adaugare produs
            {
                int type;
                cout << "Ce produs adaugati:" << endl;
                cout << "\t1. Articol vestimentar" << endl;
                cout << "\t2. Disc" << endl;
                cout << "\t3. Disc vintage" << endl;
                cout << "Tipul de produs ales: ";
                cin >> type;

                try
                {
                    switch(type)
                    {
                    case 1:
                    {
                        shared_ptr<Produs> haina(new Cloth());
                        cin >> dynamic_cast<Cloth&>(*haina);
                        stock.push_back(shared_ptr<Produs>(haina));
                        break;
                    }
                    case 2:
                    {
                        shared_ptr<Produs> disk(new Disc());
                        cin >> dynamic_cast<Disc&>(*disk);
                        stock.push_back(disk);
                        break;
                    }
                    case 3:
                    {
                        shared_ptr<Produs> old_disk(new Disc_Vintage());
                        cin >> dynamic_cast<Disc_Vintage&>(*old_disk);
                        stock.push_back(old_disk);
                        break;
                    }
                    default:
                        continue;
                    }
                }
                catch(const exception &e)
                {
                    cout << e.what();
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 2: //Stergere produs
            {
                string id;
                cout << "Ce cod are produsul pe care doriti sa-l stergeti: ";
                cin >> id;
                if(findIt(stock, id))
                {
                    auto iter = remove_if(stock.begin(), stock.end(),[&id](auto i)
                    {
                        return(i->getCod() == id);
                    });
                    stock.erase(iter, stock.end());
                }
                else
                {
                    cout << "Produs inexistent in stoc" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 3: //Modificare produs
            {
                string id;
                cout << "Ce cod are produsul pe care doriti sa-l modificati: ";
                cin >> id;
                if(findIt(stock, id))
                {
                    try
                    {
                        int new_number;
                        cout << "Noul numar de pe stoc: ";
                        cin >> new_number;
                        for(auto i : stock)
                            if(i->getCod() == id)
                            {
                                i->setNumarStoc(new_number);
                            }
                    }
                    catch(const exception &e)
                    {
                        cout << e.what();
                        sleep_for(seconds(5));
                        continue;
                    }
                }
                else
                {
                    cout << "Produs inexistent in stoc" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 4: //Afisare produs
            {
                string id;
                cout << "Ce cod are produsul pe care doriti sa-l afisati: ";
                cin >> id;
                if(findIt(stock, id))
                {
                    for(auto i : stock)
                        if(i->getCod() == id)
                        {
                            i->afisare(cout);
                            sleep_for(seconds(10));
                        }
                }
                else
                {
                    cout << "Produs inexistent in stoc" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 5: //Afisarea tuturor produselor
            {
                for(auto i : stock)
                {
                    i->afisare(cout);
                    cout << endl;
                }
                sleep_for(seconds(20));
                break;
            }
            case 6:
                return 0;//Iesire
            default:
                continue; //Orice alta varianta
            }

            break;
        }

        case 2: //Gestiune angajati
        {
            system("cls");  // Curăță ecranul înainte de orice altceva
            if(badEmployersList(employers))
            {
                cout << "Lipsa de angajati: ";
                switch(badEmployersList(employers))
                {
                case 1:
                    cout << "manager lipsa" << endl;
                    break;
                case 2:
                    cout << "asistent lipsa" << endl;
                    break;
                case 3:
                    cout << "numar insuficient de operatori de comenzi" << endl;
                    break;
                case 12:
                    cout << "manager si asistent lipsa" << endl;
                    break;
                case 13:
                    cout << "manager lipsa si numar insuficient de operatori de comenzi" << endl;
                    break;
                case 23:
                    cout << "asistent lipsa si numar insuficient de operatori de comenzi" << endl;
                    break;
                case 123:
                    cout << "numar insuficient de angajati din toate punctele de vedere" << endl;
                    break;
                }
                return 0;
            }

            int option;
            cout << "Ce doriti sa faceti cu angajatii:" << endl;
            cout << "\t1. Adaugare angajat" << endl;
            cout << "\t2. Stergere angajat" << endl;
            cout << "\t3. Modificare nume angajat" << endl;
            cout << "\t4. Afisare angajat" << endl;
            cout << "\t5. Afisarea tuturor angajatilor" << endl;
            cout << "\t6. Iesire" << endl;
            cout << "Optiunea ";
            cin >> option;

            system("cls");  // Curăță ecranul înainte de următoarea secțiune a meniului
            switch(option)
            {
            case 1://adaugare angajat
            {
                int type;
                cout << "Ce pozitie ocupa acest angajat:" << endl;
                cout << "\t1. Manager" << endl;
                cout << "\t2. Asistent" << endl;
                cout << "\t3. Operator de comenzi" << endl;
                cout << "Pozitia: ";
                cin >> type;

                try
                {
                    switch(type)
                    {
                    case 1: //manager
                    {
                        shared_ptr<Angajat> mang(new Manager());
                        cin >> dynamic_cast<Manager&>(*mang);
                        if(mang->getAge(mang->getEmploydate()) < 18)
                        {
                            cout << "Persoana minora" << endl;
                            sleep_for(seconds(1));
                            continue;
                        }
                        employers.push_back(mang);
                        break;
                    }
                    case 2:
                    {
                        shared_ptr<Angajat> asis(new Asistent());
                        cin >> dynamic_cast<Asistent&>(*asis);
                        if(asis->getAge(asis->getEmploydate()) < 18)
                        {
                            cout << "Persoana minora" << endl;
                            sleep_for(seconds(1));
                            continue;
                        }
                        employers.push_back(asis);
                        break;
                    }
                    case 3:
                    {
                        shared_ptr<Angajat> oper(new Operator_Comenzi());
                        cin >> dynamic_cast<Operator_Comenzi&>(*oper);
                        if(oper->getAge(oper->getEmploydate()) < 18)
                        {
                            cout << "Persoana minora" << endl;
                            sleep_for(seconds(1));
                            continue;
                        }
                        employers.push_back(oper);
                        break;
                    }
                    }
                }
                catch(const exception &e)
                {
                    cout << e.what() << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 2: //Stergere angajat
            {
                string id;
                cout << "Ce cod are angajatul pe care doriti sa-l stergeti: ";
                cin >> id;
                if(findIt(employers, id))
                {
                    auto iter = remove_if(employers.begin(), employers.end(),[&id](auto i)
                    {
                        return(i->getCod() == id);
                    });
                    employers.erase(iter, employers.end());
                }
                else
                {
                    cout << "Angajat inexistent" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 3: //Modificare angajat
            {
                string id;
                cout << "Ce cod are angajatul pe care doriti sa-l modificati: ";
                cin >> id;
                if(findIt(employers, id))
                {
                    try
                    {
                        string name;
                        bool surname;
                        cout << endl << "Vreti sa modificati numele(1) sau prenumele (0): ";
                        cin >> surname;
                        cout << endl << "In ce doriti sa schimbati: ";
                        cin >> name;

                        for(auto i : employers)
                            if(i->getCod() == id)
                            {
                                if(surname)
                                    i->setName(name);
                                else
                                    i->setPrenume(name);
                            }
                    }
                    catch(const exception &e)
                    {
                        cout << e.what();
                        sleep_for(seconds(5));
                        continue;
                    }
                }
                else
                {
                    cout << "Angajat inexistent" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 4: //Afisare angajat
            {
                string id;
                cout << "Ce cod are angajatul pe care doriti sa-l afisati: ";
                cin >> id;
                if(findIt(employers, id))
                {
                    for(auto i : employers)
                        if(i->getCod() == id)
                        {
                            i->afisare(cout);
                            sleep_for(seconds(10));
                        }
                }
                else
                {
                    cout << "Angajat inexistent" << endl;
                    sleep_for(seconds(5));
                    continue;
                }
                break;
            }
            case 5: //Afisarea tuturor angajatilor
            {
                for(auto i : employers)
                {
                    i->afisare(cout);
                    cout << endl;
                }
                sleep_for(seconds(20));
                break;
            }
            case 6:
                return 0;//Iesire
            default:
                continue; //Orice alta varianta
            }
            break;
        }

        case 3: //Procesare comenzi
        {
            vector<Comanda> initial_comands;
            queue<Comanda> waiting_line;

            if(failed_commands.size() != 0)
            {
                initial_comands = failed_commands;
                failed_commands.clear();
            }

            // Citim comenzile din fișier
            system("cls");
            ifstream fin("comenzi.txt");
            if(fin.good())
            {
                Comanda coman;
                while(fin >> coman)
                {
                    if(coman.ok(stock) != 0)
                    {
                        cout << "Comanda " << coman.getID() << " nu poate fi procesata: ";
                        switch(coman.ok(stock))
                        {
                        case 1:
                        {
                            cout << "produs inexistent in stoc" << endl;
                            break;
                        }
                        case 2:
                        {
                            cout << "prea multe discuri solicitate (maximum 5)" << endl;
                            break;
                        }
                        case 3:
                        {
                            cout << "prea multe articole vestimentare solicitate (maximum 3)" << endl;
                            break;
                        }
                        case 4:
                        {
                            cout << "valoare comanda sub pragul minim de 100 RON" << endl;
                            break;
                        }
                        case 23:
                        {
                            cout << "prea multe discuri (maxim 5) si articole vestimentare (maxim 3)" << endl;
                            break;
                        }
                        case 24:
                        {
                            cout << "prea multe discuri (maxim 5) si valoarea sub pragul de 100" << endl;
                            break;
                        }
                        case 34:
                        {
                            cout << "prea multe articole vestimentare (maxim 3) si valoarea sub pragul de 100" << endl;
                            break;
                        }
                        case 234:
                        {
                            cout << "prea multe produse (maxim 5 discuri si 3 articole vestimentare)  si valoare sub pragul de 100" << endl;
                            break;
                        }
                        }
                    }
                    else
                    {
                        initial_comands.push_back(coman);
                        cout << "Comanda " << coman.getID() << " acceptata." << endl;
                    }
                    sleep_for(milliseconds(30));
                }
                sleep_for(seconds(2));
                fin.close();
                system("cls");
            }
            else
            {
                cout << "Eroare la deschiderea fisierului comenzi.txt" << endl;
                sleep_for(seconds(2));
                break;
            }

            int loop = 0;
            // Prima procesare - distribuirea echilibrată a comenzilor inițiale
            cout << "Distribuirea comenzilor initiale..." << endl;
            while(!initial_comands.empty())
            {
                if(fullOperators(operators))
                {
                    cout << "Toti operatorii sunt plini. Mutam restul comenzilor in asteptare." << endl;
                    break;
                }

                // Găsim operatorul cu cel mai mic timp total de procesare
                auto min_op = min_element(operators.begin(), operators.end(),
                                          [](const shared_ptr<Operator_Comenzi>& a, const shared_ptr<Operator_Comenzi>& b)
                {
                    return a->getTotalProcessingTime() < b->getTotalProcessingTime();
                });

                if(!(*min_op)->is_full())
                {
                    initial_comands.front().setStarter(loop);
                    (*min_op)->addComand(initial_comands.front());
                    cout << "Comanda " << initial_comands.front().getID() << " asignata operatorului " << (*min_op)->getCod() << endl;
                    initial_comands.erase(initial_comands.begin());
                }
            }

            // Mutăm comenzile rămase în coada de așteptare
            while(!initial_comands.empty())
            {
                waiting_line.push(initial_comands.front());
                cout << "Comanda " << initial_comands.front().getID() << " mutata in coada de asteptare" << endl;
                initial_comands.erase(initial_comands.begin());
            }

            sleep_for(seconds(2));

            // Procesare continuă până când toate comenzile sunt terminate
            bool processing = true;

            while(processing)
            {
                system("cls");
                cout << "Loop: " << loop << endl << endl;

                // Verificăm fiecare operator
                for(auto& op : operators)
                {
                    vector<Comanda> current_commands = op->getCurrentCommands();
                    for(const auto& cmd : current_commands)
                    {
                        // Dacă comanda s-a terminat
                        if(loop - cmd.getStarter() >= cmd.getDuration().count())
                        {
                            bool can_process = true;

                            // Mai întâi verificăm dacă avem stoc suficient pentru toate produsele
                            for(const auto& product : cmd.getProducts())
                            {
                                for(const auto& item : stock)
                                {
                                    if(item->getCod() == product.first)
                                    {
                                        if(item->getNumarStoc() < product.second)
                                        {
                                            cout << "ALERTA: Stoc insuficient pentru produsul " << item->getCod()
                                                 << " in comanda " << cmd.getID() << endl;
                                            cout << "Stoc disponibil: " << item->getNumarStoc()
                                                 << ", Cantitate ceruta: " << product.second << endl;
                                            can_process = false;
                                        }
                                    }
                                }
                            }

                            if(!can_process)
                            {
                                cout << "Comanda " << cmd.getID()
                                     << " nu poate fi procesată din cauza stocului insuficient." << endl;
                                failed_commands.push_back(cmd);
                                op->removeComand(cmd);
                                continue;
                            }

                            // Dacă avem stoc suficient, actualizăm stocul
                            for(const auto& product : cmd.getProducts())
                            {
                                for(auto& item : stock)
                                {
                                    if(item->getCod() == product.first)
                                    {
                                        int new_stock = item->getNumarStoc() - product.second;
                                        item->setNumarStoc(new_stock);

                                        // Alertă pentru stoc redus
                                        if(new_stock <= 2)
                                        {
                                            cout << "ATENTIE: Stoc redus pentru produsul " << item->getCod()
                                                 << ". Stoc rămas: " << new_stock << " bucăți." << endl;
                                        }
                                    }
                                }
                            }

                            // Adăugăm comanda la lista de comenzi procesate
                            processed_comands.push_back(cmd);

                            cout << "Comanda " << cmd.getID() << " finalizata de operatorul "
                                 << op->getCod() << endl;

                            // Marcăm comanda ca procesată pentru operator
                            op->addProcessedComand(cmd.getID());
                            // Eliminăm comanda din lista operatorului
                            op->removeComand(cmd);

                            // Dacă mai avem comenzi în așteptare, asignăm una nouă
                            if(!waiting_line.empty())
                            {
                                waiting_line.front().setStarter(loop);
                                op->addComand(waiting_line.front());
                                cout << "Comanda " << waiting_line.front().getID()
                                     << " transferata din asteptare la operatorul "
                                     << op->getCod() << endl;
                                waiting_line.pop();
                            }
                        }
                    }
                }

                // Afișăm starea curentă
                cout << "\n=== Status Current ===" << endl;
                cout << "Comenzi procesate: " << processed_comands.size() << endl;
                cout << "Comenzi in asteptare: " << waiting_line.size() << endl;
                cout << "\nStarea operatorilor:\n";
                for(const auto& op : operators)
                {
                    op->afisare(cout);
                    cout << endl;
                }

                // Verificăm dacă mai avem comenzi de procesat
                processing = !waiting_line.empty();
                for(const auto& op : operators)
                {
                    if(op->nrComands() > 0)
                    {
                        processing = true;
                        break;
                    }
                }

                loop++;
                sleep_for(seconds(2)); // Pauză pentru vizualizare
            }

            // La final afișăm toate comenzile procesate
            cout << "\nToate comenzile au fost procesate!\n";
            cout << "Total comenzi procesate: " << processed_comands.size() << endl;
            cout << "Total comenzi esuate: " << failed_commands.size() << endl;
            sleep_for(seconds(10));
            break;
        }
        case 4:
        {
            int report;
            year_month_day now = year_month_day(floor<days>(system_clock::now()));
            system("cls");
            cout << "Ce raport doriti: " << endl;
            cout << "\t1. Angajatul cu cele mai multe comenzi procesate" << endl;
            cout << "\t2. Top 3 angajati dupa cele mai valoroase comenzi" << endl;
            cout << "\t3. Top 3 angajati cu cel mai mare salariu in " << now.month() << " " << now.year() << endl;
            cout << "Aleg raportul numarul ";
            cin >> report;

            switch(report)
            {
            case 1:
            {
                //Pentru angajatul cu cele mai multe comenzi procesate, ne uitam strict la operatorii de comenzi:
                auto max_op = max_element(operators.begin(), operators.end(),[](auto x, auto y)->bool
                {
                    return x->getProcessedCommands().size() < y->getProcessedCommands().size();
                });
                string header("ID,nume,prenume,CNP,data angajarii,");
                for(int i = 0; i < (*max_op)->getProcessedCommands().size(); i ++)
                {
                    if(i + 1 < (*max_op)->getProcessedCommands().size())
                        header = header + "ID comanda " + to_string(i + 1) + ',';
                    else
                        header = header + "ID comanda " + to_string(i + 1);

                }
                ofstream fout("most commands.csv");
                if(fout)
                {
                    fout << header << endl;
                    (*max_op)->afisare_raport(fout);
                    fout << endl;
                    fout.close();
                }
                break;
            }
            case 2:
            {
                if(processed_comands.empty())
                {
                    cout << "Nu exista comenzi procesate!" << endl;
                    sleep_for(seconds(2));
                    break;
                }

                // Sortăm comenzile procesate după valoarea totală
                sort(processed_comands.begin(), processed_comands.end(), [&stock](const Comanda& i, const Comanda& j)
                {
                    return i.getPretTotal(stock) > j.getPretTotal(stock);
                });

                vector<pair<string, Comanda>> top3;

                // Construim top 3
                for(const auto& comanda : processed_comands)
                {
                    for(const auto& op : operators)
                    {
                        if(op->findDoneCommand(comanda.getID()) && !findOperator(op->getNume(), top3))
                        {
                            top3.push_back(make_pair(op->getNume(), comanda));
                            break;  // Trecem la următoarea comandă după ce găsim operatorul
                        }
                    }
                    if(top3.size() >= 3) break;  // Ne oprim după ce avem 3 înregistrări
                }


                if(top3.empty())
                {
                    cout << "Nu s-au gasit inregistrari pentru top 3!" << endl;
                    sleep_for(seconds(2));
                    break;
                }

                string header = "Nume angajat,ID comanda,Valoare comanda";
                ofstream fout("Top 3 angajati cu cele mai valoroase comenzi.csv");

                if(fout)
                {
                    // Scriem header-ul
                    fout << header << endl;

                    // Scriem datele
                    for(auto entry : top3)
                    {
                        double valoare_comanda = entry.second.getPretTotal(stock);
                        fout << entry.first << ","
                             << entry.second.getID() << ","
                             << valoare_comanda << endl;
                    }

                    fout.close();
                }
                else
                {
                    cout << "Eroare la deschiderea fisierului pentru scriere!" << endl;
                    sleep_for(seconds(1));
                }

                break;
            }
            case 3:
            {
                vector<pair<string,double>> top3;
                sort(employers.begin(), employers.end(), [&stock, &processed_comands](auto i, auto j)->bool
                {
                    return i->currentSalary(stock, processed_comands) > j->currentSalary(stock, processed_comands);
                });
                top3.push_back(pair<string,double>(employers[0]->getNume(), employers[0]->currentSalary(stock,processed_comands)));
                top3.push_back(pair<string,double>(employers[1]->getNume(), employers[1]->currentSalary(stock,processed_comands)));
                top3.push_back(pair<string,double>(employers[2]->getNume(), employers[2]->currentSalary(stock,processed_comands)));

                sort(top3.begin(), top3.end(), [](auto i, auto j)->bool
                {
                    return i.first < j.first;
                });
                ofstream fout("Top 3 salarii.csv");
                if(fout)
                {
                    fout << "Nume angajat,Salariul curent" << endl;
                    for(auto i : top3)
                        fout << i.first << ',' << i.second << endl;
                }
                break;
            }
            default:
                continue;
            }
            break;
        }
        case 5:
            return 0;

        default:
            continue;
        }

    }
}
