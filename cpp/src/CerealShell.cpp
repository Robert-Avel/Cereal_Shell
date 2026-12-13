#include "Function.hpp"
#include "CerealShell.hpp"
#include "Lexer.hpp"
#include "PStatus.hpp"
#include "Parser.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include "Wrapper.hpp"
#include <readline/readline.h>
#include <readline/history.h>


static void printError(cs::PStatus err, std::string input_head) {
    switch (err) {
        case cs::FAIL:
            std::cout << FG_RED << input_head << " Fatal Error" << RESET << "\n";
            break;
        case cs::EXPECTED_NAME_FUNCTION:
            std::cout << FG_RED << input_head << " Syntax Error: Expected Name Function" << RESET << "\n";
            break;
        case cs::LEXER_ERROR:
            std::cout << FG_RED << input_head << " Lexer Error: Invalid Expression" << RESET << "\n";
            break;
        case cs::EXPECTED_SEMI_COLON:
            std::cout << FG_RED << input_head << " Syntax Error: Expected Semi Colon" << RESET << "\n";
            break;
        case cs::KW_ARGS_ONLY_ERROR:
            std::cout << FG_RED << input_head << " Syntax Error: Positional Args after Named Args are not allowed" << RESET << "\n";
            break;
        case cs::EXPECTED_EXPRESSION:
            std::cout << FG_RED << input_head << " Syntax Error: Expected Expression" << RESET << "\n";
            break;
        case cs::DASH_WITH_UNSIGNED:
            std::cout << FG_RED << input_head << " Syntax Error: Cannot convert in negative number with unsigned" << RESET << "\n";
            break;
        case cs::NOT_FOUND:
            std::cout << FG_RED << input_head << " Function Not Found in System" << RESET << "\n";
            break;
        case cs::FUNCTION_NULL:
            std::cout << FG_RED << input_head << " Function Found, but not exectuted! (NULL function)" << RESET << "\n";
            break;
        case cs::NO_INPUT:
            std::cout << FG_RED << input_head << " No input!" << RESET << "\n";
            break;
        case cs::CONTINUE:
        case cs::SUCCESS:
            break;
    }
}



cs::WrapperFunction* cs::CerealShell::getFunction(const std::string& name) {
    if(this->reg_fun.find(name) != this->reg_fun.end()) {
        return &this->reg_fun.at(name);
    } else return nullptr;
}


bool cs::CerealShell::newFunction(std::string name, cs::WrapperFunction f) {
    if(reg_fun.find(name) == reg_fun.end()) {
        reg_fun.insert({name, f});
        return true;
    } else return false;
}

cs::PStatus cs::CerealShell::start(std::string input) {
    if(input.empty()) {return cs::NO_INPUT;}

    cs::Lexer lxr(input);
    lxr.start();

    cs::Parser psr;
    auto r = psr.start(lxr.getLexemas());
    if(r != cs::SUCCESS) {return r;}

    for(const cs::Function& f: psr.getFunctions()) {
        cs::WrapperFunction* wf = this->getFunction(f.getName());
        if (wf == nullptr) {return cs::NOT_FOUND;}
        if(*wf == nullptr) {return cs::FUNCTION_NULL;}
        (*wf)(f);
    }
    return cs::SUCCESS;
}

void cs::CerealShell::initLoop(std::string input_head) {
	std::string input_std;
    char* input_c = NULL;
    while (1) {
        std::stringstream input_heaf_buffer;
        input_heaf_buffer << FG_BLUE << input_head << RESET;
        input_c = readline(input_heaf_buffer.str().c_str());

        if(input_c == NULL) {printError(FAIL, input_head);}
        add_history(input_c);
        input_std = input_c;
        free(input_c); input_c = NULL;

        if(input_std == "quit") {break;}
        auto end = this->start(input_std);
        if(end != cs::SUCCESS) {printError(end, input_head);}
    }
}
