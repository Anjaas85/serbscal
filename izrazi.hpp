#ifndef   IZRAZI_HPP
#define IZRAZI_HPP

#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <string>

#define NEBITAN(x)  {void(x)}

using namespace std;

class Izraz{
public:
    virtual ~Izraz(){}
    virtual int Izracunaj() const=0;
    virtual Izraz* Kopija() const=0;
};

class Konstanta:public Izraz{
public:
    Konstanta(int vrednost):_Vrednost(vrednost){}
    int Izracunaj() const;
    Izraz* Kopija() const;
private:
    int _Vrednost;
};

class Promenljiva: public Izraz{
public:
    Promenljiva(const string& naziv): _Naziv(naziv){}
    int Izracunaj()const;
    Izraz* Kopija() const;
private:
    string _Naziv;
};

class Binarni : public Izraz{
public:
    ~Binarni();
    Binarni(Izraz* levi, Izraz* desni): _Levi(levi->Kopija()), _Desni(desni->Kopija()){}
private:
    Binarni(const Binarni&);
    Binarni & operator = (const Binarni&);
protected:
    Izraz *_Levi;
    Izraz* _Desni;
};
class Zbir: public Binarni{
public:
    Zbir(Izraz* levi,Izraz*desni): Binarni(levi,desni){}
     int Izracunaj()const;
    Izraz* Kopija() const;
};

class Proizvod: public Binarni{
public:
    Proizvod(Izraz* levi,Izraz*desni): Binarni(levi,desni){}
     int Izracunaj()const;
    Izraz* Kopija() const;
};
class Mod: public Binarni{
public:
    Mod(Izraz* levi,Izraz*desni): Binarni(levi,desni){}
     int Izracunaj()const;
    Izraz* Kopija() const;
};

class Vece: public Binarni{
public:
    Vece(Izraz* levi,Izraz*desni): Binarni(levi,desni){}
    int Izracunaj()const;
    Izraz* Kopija() const;
};

class Manje: public Binarni{
public:
    Manje(Izraz* levi,Izraz*desni): Binarni(levi,desni){}
    int Izracunaj()const;
    Izraz* Kopija() const;
};

#endif