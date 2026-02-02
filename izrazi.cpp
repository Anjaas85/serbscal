#include "izrazi.hpp"

extern map<string, int> promenljive;

int Konstanta::Izracunaj() const{
    return _Vrednost;
}
Izraz* Konstanta::Kopija() const{
    return new Konstanta(_Vrednost);
}
/////////////////////////////////////////////////////////////////////
int Promenljiva::Izracunaj() const{
    return promenljive[_Naziv];
}
Izraz* Promenljiva::Kopija() const{
    return new Promenljiva(_Naziv);
}
///////////////////////////////////////////////////////////////////////////

Binarni::~Binarni(){
    delete _Levi;
    delete _Desni;
}

int Zbir::Izracunaj() const{
    return _Levi->Izracunaj() + _Desni->Izracunaj();
}
Izraz* Zbir::Kopija() const{
    return new Zbir(_Levi,_Desni);
}

int Proizvod::Izracunaj() const{
    return _Levi->Izracunaj() * _Desni->Izracunaj();
}
Izraz* Proizvod::Kopija() const{
    return new Proizvod(_Levi,_Desni);
}

int Mod::Izracunaj() const{
    return _Levi->Izracunaj() % _Desni->Izracunaj();
}
Izraz* Mod::Kopija() const{
    return new Mod(_Levi,_Desni);
}

int Vece::Izracunaj() const{
    return _Levi->Izracunaj() > _Desni->Izracunaj();
}
Izraz* Vece::Kopija() const{
    return new Vece(_Levi,_Desni);
}

int Manje::Izracunaj() const{
    return _Levi->Izracunaj() < _Desni->Izracunaj();
}
Izraz* Manje::Kopija() const{
    return new Manje(_Levi,_Desni);
}

