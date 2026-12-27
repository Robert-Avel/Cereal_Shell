#include "ArgToken2.hpp"
#include <exception>
#include <string>
#include <variant>

#define _GETTTER_BODY(type)                     \
    if(std::holds_alternative<type>(value)) {   \
        return &std::get<type>(value);          \
    }                                           \
    else return NULL;


#define _CONVERTER_BODY(type)            \
	auto num_type = getNumType();        \
	switch(num_type) {                   \
       	case SHORT:                      \
			return (type) *getArg_s();   \
       	case INT:                        \
			return (type) *getArg_i();   \
       	case LONG:                       \
			return (type) *getArg_l();   \
       	case LONGLONG:                   \
			return (type) *getArg_ll();  \
       	case USHORT:                     \
			return (type) *getArg_us();  \
       	case UINT:                       \
			return (type) *getArg_ui();  \
       	case ULONG:                      \
			return (type) *getArg_ul();  \
       	case ULONGLONG:                  \
			return (type) *getArg_ull(); \
        default:                         \
        	throw std::exception();      \
	}


void cs::ArgToken::setVar(cs::ArgVar v) {value = v;}


cs::ArgToken::NumericType cs::ArgToken::getNumType() const
{
	if(std::holds_alternative<short>(value)) {return SHORT;}
	else if(std::holds_alternative<int>(value)) {return INT;}
	else if(std::holds_alternative<long>(value)) {return LONG;}
	else if(std::holds_alternative<long long>(value)) {return LONGLONG;}
	else if(std::holds_alternative<unsigned short>(value)) {return USHORT;}
	else if(std::holds_alternative<unsigned int>(value)) {return UINT;}
	else if(std::holds_alternative<unsigned long>(value)) {return ULONG;}
	else if(std::holds_alternative<unsigned long long>(value)) {return ULONGLONG;}
	else {return NON;}
}


const short* cs::ArgToken::getArg_s () const {_GETTTER_BODY(short)}
const int* cs::ArgToken::getArg_i () const {_GETTTER_BODY(int)}
const long* cs::ArgToken::getArg_l () const {_GETTTER_BODY(long)}
const long long* cs::ArgToken::getArg_ll () const {_GETTTER_BODY(long long)}
const unsigned short* cs::ArgToken::getArg_us () const { _GETTTER_BODY(unsigned short)}
const unsigned int* cs::ArgToken::getArg_ui () const { _GETTTER_BODY(unsigned int)}
const unsigned long* cs::ArgToken::getArg_ul () const { _GETTTER_BODY(unsigned long)}
const unsigned long long* cs::ArgToken::getArg_ull () const { _GETTTER_BODY(unsigned long long)}


const short cs::ArgToken::getConvertArg_s () const {_CONVERTER_BODY(short)}
const int cs::ArgToken::getConvertArg_i () const {_CONVERTER_BODY(int)}
const long cs::ArgToken::getConvertArg_l () const {_CONVERTER_BODY(long)}
const long long cs::ArgToken::getConvertArg_ll () const {_CONVERTER_BODY(long long)}
const unsigned short cs::ArgToken::getConvertArg_us () const {_CONVERTER_BODY(unsigned short)}
const unsigned int cs::ArgToken::getConvertArg_ui () const {_CONVERTER_BODY(unsigned int)}
const unsigned long cs::ArgToken::getConvertArg_ul () const {_CONVERTER_BODY(unsigned long)}
const unsigned long long cs::ArgToken::getConvertArg_ull () const {_CONVERTER_BODY(unsigned long long)}



void cs::NamedArgToken::setKey(std::string k) {key = k;}
const std::string& cs::NamedArgToken::getKey() const {return key;}

void cs::PositionalArgToken::setKey(position k) {key = k;}
const cs::position& cs::PositionalArgToken::getKey() const {return key;}
