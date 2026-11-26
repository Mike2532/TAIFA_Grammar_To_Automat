#include "src/tokenizer/Tokenizer.h"
#include "src/postfixconverter/PostfixConverter.h"
#include "src/nfabuilder/NfaBuilder.h"
#include "src/nfaprinter/NfaPrinter.h"
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream inputFile("inputs/input.txt");
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input file" << std::endl;
        return 1;
    }

    std::string input;
    std::getline(inputFile, input);

    Tokenizer tokenizer;
    TokenList tokens = tokenizer.Tokenize(input);

    PostfixConverter converter;
    TokenList postfix = converter.Convert(tokens);

    NfaBuilder builder;
    Nfa nfa = builder.Build(postfix);

    NfaPrinter printer;
    printer.Print(nfa, std::cout);
}