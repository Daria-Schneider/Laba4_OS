#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>

#include "pi.h"
#include "translation.h"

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
    std::cout << "Lab 4. Static linking" << std::endl;
    std::cout << "Commands: 0-info, 1 K-Pi, 2 X-translation, quit-exit" << std::endl;
    
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        
        if (line == "quit") break;
        if (line.empty()) continue;
        
        auto tokens = split(line);
        
        if (tokens[0] == "0") {
            std::cout << "Pi: Leibniz series" << std::endl;
            std::cout << "translation: to binary" << std::endl;
        }
        else if (tokens[0] == "1") {
            if (tokens.size() != 2) {
                std::cout << "Error: need 1 argument" << std::endl;
                continue;
            }
            try {
                int K = std::stoi(tokens[1]);
                if (K < 0) {
                    std::cout << "Error: K >= 0" << std::endl;
                    continue;
                }
                float result = Pi(K);
                std::cout << "Pi(" << K << ") = " << result << std::endl;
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
                std::cout << "Error: need 1 argument" << std::endl;
                continue;
            }
            try {
                long x = std::stol(tokens[1]);
                char* result = translation(x);
                std::cout << "translation(" << x << ") = " << result << std::endl;
                free(result);
            } catch (const std::invalid_argument& e) {
                std::cout << "Error: invalid argument - not a number" << std::endl;
            } catch (const std::out_of_range& e) {
                std::cout << "Error: number out of range" << std::endl;
            } catch (...) {
                std::cout << "Error: bad argument" << std::endl;
            }
        }
        else {
            std::cout << "Unknown command" << std::endl;
        }
    }
    
    return 0;
}