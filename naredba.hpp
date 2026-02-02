#ifndef NAREDBA_HPP
#define NAREDBA_HPP

#include <iostream>
#include <string>
#include <map>

#include "izrazi.hpp"

using namespace std;

class Naredba{
    
public:
    virtual ~Naredba(){}
    virtual void Izvrsi() =0;
    virtual Naredba* Kopija() const=0;
};

class Blok:public Naredba{
public:
    Blok(const vector<Naredba*> &n):_Naredbe(n){}
    ~Blok();
    void Izvrsi();
    Naredba* Kopija()const;
private:
    Blok(const Blok&);
    Blok& operator=(const Blok&);
    vector<Naredba*> _Naredbe;
};
class IspisS: public Naredba{
public:
    IspisS(const string& s):_String(s){}
    void Izvrsi();
    Naredba* Kopija()const;
private:
    string _String;
};
class IspisE: public Naredba{
public:
    IspisE(Izraz* i):_Izraz(i->Kopija()){}
    ~IspisE();
    void Izvrsi();
    Naredba* Kopija()const;
private:
    IspisE(const IspisE&);
    IspisE& operator =(const IspisE&);
    Izraz* _Izraz;
};
class Dodela: public Naredba{
public:
    Dodela(const string& id, Izraz *i):_Id(id), _Izraz(i->Kopija()){}
    ~Dodela();
    void Izvrsi();
    Naredba* Kopija()const;
private:
    Dodela(const Dodela &);
    Dodela& operator=(const Dodela &);
    
    string _Id;
    Izraz * _Izraz;
};

class UslovSaInace: public Naredba{
public:
    UslovSaInace(Izraz *i, Naredba *n1, Naredba *n2): _Izraz(i->Kopija()), _N1(n1->Kopija()), _N2(n2->Kopija()){}
    ~UslovSaInace();
    void Izvrsi() ;
    Naredba* Kopija()const;
private:
    UslovSaInace(const UslovSaInace&);
    UslovSaInace& operator =(const UslovSaInace&);
    
    Izraz* _Izraz;
    Naredba * _N1;
    Naredba* _N2;
    int _rbr;
};

class UslovBezInace: public Naredba{
public:
    UslovBezInace(Izraz *i, Naredba *n1): _Izraz(i->Kopija()), _N1(n1->Kopija()){}
    ~UslovBezInace();
    void Izvrsi() ;
    Naredba* Kopija()const;
private:
    UslovBezInace(const UslovBezInace&);
    UslovBezInace& operator =(const UslovBezInace&);
    
    Izraz* _Izraz;
    Naredba * _N1;
    int _rbr;
};

class Petlja:public Naredba{
public:
    Petlja(Izraz *i, Naredba* n):_Izraz(i->Kopija()),_N(n->Kopija()){}
    ~Petlja();
    void Izvrsi();
    Naredba *Kopija()const;
    
private:
    Petlja(const Petlja&);
    Petlja& operator =(const Petlja&);
    
    Izraz * _Izraz;
    Naredba *_N;
    int _rbr;
};


#endif