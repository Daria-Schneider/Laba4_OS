#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>
#include "crossplatform.h"

typedef float (*PiFunc)(int);
typedef char* (*TranslationFunc)(long);

class LibraryManager {
    library_handle_t piHandle;
    library_handle_t translationHandle;
    PiFunc piFunc;
    TranslationFunc translationFunc;
    int piImpl;
    int translationImpl;
    
public:
    LibraryManager() : piHandle(nullptr), translationHandle(nullptr), 
                      piFunc(nullptr), translationFunc(nullptr), 
                      piImpl(1), translationImpl(1) {}
    
    ~LibraryManager() {
        if (piHandle) CpFreeLibrary(piHandle);
        if (translationHandle) CpFreeLibrary(translationHandle);
    }
    
    bool loadPi(int impl) {
        if (piHandle && piImpl != impl) {
            CpFreeLibrary(piHandle);
            piHandle = nullptr;
            piFunc = nullptr;
        }
        
        std::string libName = "libs/pi";
        libName += std::to_string(impl);
        libName += CpGetLibraryExtension();
        
        piHandle = CpLoadLibrary(libName.c_str());
        if (!piHandle) {
            std::cerr << "Failed to load library: " << libName << std::endl;
            return false;
        }
        
        piFunc = (PiFunc)CpGetProcAddress(piHandle, "Pi");
        if (!piFunc) {
            std::cerr << "Failed to get Pi function from: " << libName << std::endl;
            CpFreeLibrary(piHandle);
            piHandle = nullptr;
            return false;
        }
        
        piImpl = impl;
        return true;
    }
    
    bool loadTranslation(int impl) {
        if (translationHandle && translationImpl != impl) {
            CpFreeLibrary(translationHandle);
            translationHandle = nullptr;
            translationFunc = nullptr;
        }
        
        std::string libName = "libs/translation";
        libName += std::to_string(impl);
        libName += CpGetLibraryExtension();
        
        translationHandle = CpLoadLibrary(libName.c_str());
        if (!translationHandle) {
            std::cerr << "Failed to load library: " << libName << std::endl;
            return false;
        }
        
        translationFunc = (TranslationFunc)CpGetProcAddress(translationHandle, "translation");
        if (!translationFunc) {
            std::cerr << "Failed to get translation function from: " << libName << std::endl;
            CpFreeLibrary(translationHandle);
            translationHandle = nullptr;
            return false;
        }
        
        translationImpl = impl;
        return true;
    }
    
    void switchImpl() {
        int newPi = (piImpl == 1) ? 2 : 1;
        int newTrans = (translationImpl == 1) ? 2 : 1;
        
        library_handle_t oldPiHandle = piHandle;
        library_handle_t oldTransHandle = translationHandle;
        PiFunc oldPiFunc = piFunc;
        TranslationFunc oldTransFunc = translationFunc;
        int oldPiImpl = piImpl;
        int oldTransImpl = translationImpl;
        
        bool piLoaded = loadPi(newPi);
        bool transLoaded = loadTranslation(newTrans);
        
        if (piLoaded && transLoaded) {
            if (oldPiHandle && oldPiHandle != piHandle) CpFreeLibrary(oldPiHandle);
            if (oldTransHandle && oldTransHandle != translationHandle) CpFreeLibrary(oldTransHandle);
            
            std::cout << "Switched to: Pi(" << (newPi == 1 ? "Leibniz" : "Wallis") 
                      << "), translation(" << (newTrans == 1 ? "binary" : "ternary") << ")" << std::endl;
        } else {
            if (!piLoaded) {
                piHandle = oldPiHandle;
                piFunc = oldPiFunc;
                piImpl = oldPiImpl;
            }
            if (!transLoaded) {
                translationHandle = oldTransHandle;
                translationFunc = oldTransFunc;
                translationImpl = oldTransImpl;
            }
            std::cout << "Switch failed, keeping old implementations" << std::endl;
        }
    }
    
    void printInfo() {
        std::cout << "Current implementations:" << std::endl;
        std::cout << "  Pi: " << (piImpl == 1 ? "Leibniz series" : "Wallis formula") << std::endl;
        std::cout << "  Translation: to " << (translationImpl == 1 ? "binary" : "ternary") << " system" << std::endl;
    }
    
    float callPi(int K) {
        if (!piFunc) {
            std::cerr << "Error: Pi function not loaded" << std::endl;
            return -1.0f;
        }
        return piFunc(K);
    }
    
    char* callTranslation(long x) {
        if (!translationFunc) {
            std::cerr << "Error: translation function not loaded" << std::endl;
            return nullptr;
        }
        return translationFunc(x);
    }
};

std::vector<std::string> split(const std::string& str) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    LibraryManager lib;
    
    if (!lib.loadPi(1)) {
        std::cout << "Error: Failed to load Pi library" << std::endl;
        return 1;
    }
    if (!lib.loadTranslation(1)) {
        std::cout << "Error: Failed to load translation library" << std::endl;
        return 1;
    }
    
    std::cout << "Lab 4. Dynamic library loading" << std::endl;
    std::cout << "======================================" << std::endl;
    lib.printInfo();
    std::cout << "======================================" << std::endl;
    std::cout << "Commands:" << std::endl;
    std::cout << "  0          - switch implementations" << std::endl;
    std::cout << "  1 K        - calculate Pi(K)" << std::endl;
    std::cout << "  2 X        - translate X to current system" << std::endl;
    std::cout << "  info       - show current implementations" << std::endl;
    std::cout << "  quit       - exit program" << std::endl;
    std::cout << "======================================" << std::endl;
    
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        
        if (line == "quit") break;
        if (line.empty()) continue;
        
        auto tokens = split(line);
        
        if (tokens[0] == "0") {
            lib.switchImpl();
        }
        else if (tokens[0] == "info") {
            lib.printInfo();
        }
        else if (tokens[0] == "1") {
            if (tokens.size() != 2) {
                std::cout << "Error: need 1 argument (K)" << std::endl;
                continue;
            }
            try {
                int K = std::stoi(tokens[1]);
                if (K < 0) {
                    std::cout << "Error: K must be >= 0" << std::endl;
                    continue;
                }
                float res = lib.callPi(K);
                std::cout << "Pi(" << K << ") = " << res << std::endl;
            } catch (const std::invalid_argument& e) {
                std::cout << "Error: invalid argument - not a number" << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "Error: number out of range" << std::endl;
            } catch (...) {
                std::cout << "Error: bad argument" << std::endl;
            }
        }
        else if (tokens[0] == "2") {
            if (tokens.size() != 2) {
                std::cout << "Error: need 1 argument (X)" << std::endl;
                continue;
            }
            try {
                long x = std::stol(tokens[1]);
                char* res = lib.callTranslation(x);
                if (res) {
                    std::cout << "translation(" << x << ") = " << res << std::endl;
                    free(res);
                }
            } catch (const std::invalid_argument& e) {
                std::cout << "Error: invalid argument - not a number" << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "Error: number out of range" << std::endl;
            } catch (...) {
                std::cout << "Error: bad argument" << std::endl;
            }
        }
        else {
            std::cout << "Unknown command. Type 'info' for help." << std::endl;
        }
    }
    
    std::cout << "Program finished." << std::endl;
    return 0;
}