#include "ArgToken2.hpp"
#include <string>
#include <variant>

#define _GETTTER_BODY(type)                     \
    if(std::holds_alternative<type>(value)) {          \
        return &std::get<type>(value);                 \
    }                                                        \
    else return NULL;


void cs::ArgToken::setVar(cs::ArgVar v) {value = v;}


const short* cs::ArgToken::getArg_s () const {_GETTTER_BODY(short)}
const int* cs::ArgToken::getArg_i () const {_GETTTER_BODY(int)}
const long* cs::ArgToken::getArg_l () const {_GETTTER_BODY(long)}
const long long* cs::ArgToken::getArg_ll () const {_GETTTER_BODY(long long)}
const unsigned short* cs::ArgToken::getArg_us () const { _GETTTER_BODY(unsigned short)}
const unsigned int* cs::ArgToken::getArg_ui () const { _GETTTER_BODY(unsigned int)}
const unsigned long* cs::ArgToken::getArg_ul () const { _GETTTER_BODY(unsigned long)}
const unsigned long long* cs::ArgToken::getArg_ull () const { _GETTTER_BODY(unsigned long long)}


void cs::NamedArgToken::setKey(std::string k) {key = k;}
const std::string& cs::NamedArgToken::getKey() const {return key;}

void cs::PositionalArgToken::setKey(position k) {key = k;}
const cs::position& cs::PositionalArgToken::getKey() const {return key;}
