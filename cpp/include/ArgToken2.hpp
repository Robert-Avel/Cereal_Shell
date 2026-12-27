#ifndef NARGTOKEM_HPP
#define NARGTOKEM_HPP

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace cs {
    using position = unsigned int;
    using ArgVar = std::variant<
    	short,
     	int,
	    long,
		long long,
		unsigned short,
		unsigned int,
		unsigned long,
		unsigned long long,
	    std::string,
	    bool
    >;
}

namespace cs {
    class ArgToken {
        cs::ArgVar value;

        enum NumericType {
        	NON,
        	SHORT,
         	INT,
          	LONG,
           	LONGLONG,
           	USHORT,
           	UINT,
           	ULONG,
           	ULONGLONG
        };

        NumericType getNumType() const;

        public:
            ArgToken() = delete;
            ArgToken(cs::ArgVar value_): value(value_) {}
            void setVar(cs::ArgVar v);

            const short* getArg_s () const;
            const int* getArg_i () const;
            const long* getArg_l () const;
            const long long* getArg_ll () const;

            const unsigned short* getArg_us () const;
            const unsigned int* getArg_ui () const;
            const unsigned long* getArg_ul () const;
            const unsigned long long* getArg_ull () const;

            const std::string* getArg_cc () const;
            const bool* getArg_b () const;

            const short getConvertArg_s () const;
            const int getConvertArg_i () const;
            const long getConvertArg_l () const;
            const long long getConvertArg_ll () const;
            const unsigned short getConvertArg_us () const;
            const unsigned int getConvertArg_ui () const;
            const unsigned long getConvertArg_ul () const;
            const unsigned long long getConvertArg_ull () const;

            bool isConvertable(const NumericType to);
    };


    class NamedArgToken: public cs::ArgToken {
        std::string key;

        public:
            NamedArgToken() = delete;
            NamedArgToken(std::string key_, cs::ArgVar value_):
            ArgToken(value_), key(key_) {}

            void setKey(std::string k);
            const std::string& getKey() const;
    };


    class PositionalArgToken: public cs::ArgToken {
        position key;

        public:
            PositionalArgToken() = delete;
            PositionalArgToken(cs::position key_, cs::ArgVar value_):
            ArgToken(value_), key(key_) {}

            void setKey(cs::position k);
            const cs::position& getKey() const;
    };

    using PositionalArgList = std::vector<cs::PositionalArgToken>;
    using NamedArgList = std::unordered_map<std::string, cs::NamedArgToken>;
    using FlagArgList = std::unordered_map<std::string, bool>;
}

#endif
