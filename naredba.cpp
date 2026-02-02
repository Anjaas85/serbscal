#include "naredba.hpp"
#include <map>
map<string,int> promenljive;

map<int,string> stampa;
int brojac=0;
int br_labela=0;
int ind1=0;
Blok::~Blok(){
    //todo
    for(unsigned i=0; i<_Naredbe.size();i++){
        delete _Naredbe[i];
    }
}

void Blok::Izvrsi(){
    for(unsigned i=0; i<_Naredbe.size();i++){
        _Naredbe[i]->Izvrsi();
    }
    
}
Naredba* Blok::Kopija()const{
    vector<Naredba*> v(_Naredbe.size());
    for(unsigned i=0; i<_Naredbe.size();i++){
        v[i] = _Naredbe[i]->Kopija();
    }
    return new Blok(v);
}

void IspisS::Izvrsi(){
    brojac++;
    stampa[brojac] = ".asciz \""+_String+"\\n\"";
    cout <<"lea rdi, s"<<brojac<<endl;
    cout<<"xor rax,rax\n";
    cout<<"call printf\n\n";
    
}
Naredba* IspisS::Kopija()const{
    return new IspisS(_String);
}

void IspisE::Izvrsi(){
    cout<<"lea rdi, s0\n";
    cout<<"mov rsi, "<<_Izraz->Izracunaj()<<endl;
    cout<<"xor rax,rax\n";
    cout<<"call printf\n\n";
}
Naredba* IspisE::Kopija()const{
    return new IspisE(_Izraz);
}
IspisE::~IspisE(){
    delete _Izraz;
}

Dodela::~Dodela(){
    delete _Izraz;
}
void Dodela::Izvrsi(){
    promenljive[_Id] = _Izraz->Izracunaj();
}
Naredba* Dodela::Kopija()const{
    return new Dodela(_Id,_Izraz);
}

UslovSaInace::~UslovSaInace(){
    delete _Izraz;
    delete _N1;
    delete _N2;
}
void UslovSaInace::Izvrsi() {
    
    br_labela++;
    _rbr = br_labela;
    cout<<"mov r8, "<<_Izraz->Izracunaj()<<endl;
    cout<<"cmp r8, 0"<<endl;
    cout<<"jng inace"<<_rbr<<endl;
    _N1->Izvrsi();
    cout<<"jmp nastavak"<<_rbr<<endl;
    cout<<"\ninace"<<_rbr<<":"<<endl;
    _N2->Izvrsi();
    cout<<"\nnastavak"<<_rbr<<":"<<endl;
    
    /*if(_Izraz->Izracunaj())
        _N1->Izvrsi();
    else _N2->Izvrsi();*/
}
Naredba* UslovSaInace::Kopija()const{
    return new UslovSaInace(_Izraz,_N1,_N2);
}

UslovBezInace::~UslovBezInace(){
    delete _Izraz;
    delete _N1;
}
void UslovBezInace::Izvrsi() {
    br_labela++;
    _rbr = br_labela;
    cout<<"mov r8, "<<_Izraz->Izracunaj()<<endl;
    cout<<"cmp r8, 0"<<endl;
    cout<<"jng nastavak"<<_rbr<<endl;
    _N1->Izvrsi();
    cout<<"\nnastavak"<<_rbr<<":"<<endl;
}
Naredba* UslovBezInace::Kopija()const{
    return new UslovBezInace(_Izraz,_N1);
}


Petlja::~Petlja() {
    delete _Izraz;
    delete _N;
}
void Petlja::Izvrsi() {
    while(_Izraz->Izracunaj() != 0)
        _N->Izvrsi();
}
Naredba* Petlja::Kopija()const{
    return new Petlja(_Izraz,_N);
}
