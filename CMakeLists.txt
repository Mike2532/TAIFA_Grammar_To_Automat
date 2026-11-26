cmake_minimum_required(VERSION 4.0)
project(TAIFA_Grammar_To_Automat)

set(CMAKE_CXX_STANDARD 20)

add_executable(TAIFA_Grammar_To_Automat main.cpp
        src/Token.h
        src/tokenizer/Tokenizer.h
        src/tokenizer/Tokenizer.cpp
        src/postfixconverter/PostfixConverter.h
        src/postfixconverter/PostfixConverter.cpp
        src/nfa/Nfa.h
        src/nfa/Nfa.cpp
        src/nfabuilder/NfaBuilder.h
        src/nfabuilder/NfaBuilder.cpp
        src/nfaprinter/NfaPrinter.h
        src/nfaprinter/NfaPrinter.cpp)
