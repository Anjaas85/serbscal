%option noyywrap
%option nounput
%option noinput

%{

#include <cstdlib>
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include "izrazi.hpp"
#include "naredba.hpp"
using namespace std;

#include "parser.tab.hpp"

%}



%%
dok                         {return dok;}
radi                        {return radi;}
ispisi                      {return ispisi;}
pocetak                     {return pocetak;}
kraj                        {return kraj;}
mod                         {return mod_token;}
ako_je                      {return ako_je;}
onda                        {return onda;}
inace                       {return inace;}
:=                          {return dodela;}
["]([^"]|\\["])*["]         {   string pom = string(yytext);
                                yylval.s = new string(pom.substr(1,pom.size()-2));
                                return string_token;}
[0-9]+                      {   yylval.b = atoi(yytext);
                                return broj;}
0|[1-9][0-9]*              {   yylval.b = strtol(yytext,&yytext,16);
                                return broj;
                            }
[a-zA-Z_][a-zA-Z_0-9]*      {   yylval.s = new string(yytext);
                                return id;}
[.;+*():<>]                    {return *yytext;}
[ \t\n]                       {}
.                           {   cerr<<"Leksicka greska: "<< yytext<<endl;
                                exit(EXIT_FAILURE);
                            }


%%