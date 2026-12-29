#include "PStatus.hpp"
#include <unordered_map>
#include <string>
#include "Wrapper.hpp"
#include "Function.hpp"


#define CS_BOOL                   BOOL
#define CS_STRING                 STRING
#define CS_SHORT                  SHORT
#define CS_INT                    INT
#define CS_LONG                   LONG
#define CS_LONG_LONG              LONG_LONG
#define CS_UNSIGNED_SHORT         UNSIGNED_SHORT
#define CS_UNSIGNED_INT           UNSIGNED_INT
#define CS_UNSIGNED_LONG          UNSIGNED_LONG
#define CS_UNSIGNED_LONG_LONG     UNSIGNED_LONG_LONG


namespace cs
{
    typedef void (*WrapperFunction) (const cs::Function&);
    using FunctionMap = std::unordered_map<std::string, WrapperFunction> ;

    class CerealShell {
        FunctionMap reg_fun;

        public:
            CerealShell() = default;

            WrapperFunction* getFunction(const std::string& name);
            bool newFunction(std::string name, WrapperFunction f);
            cs::PStatus start(std::string input);
            void initLoop(std::string input_head = "<Cereal_Shell_> ");
    };
};
