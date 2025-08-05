#include <iostream>
#include "bcrypt.h"
#include <string>



void Verificaentrada(std::string entrada, std::string hash){
    if(bcrypt::validatePassword(entrada, hash) == 1){
        std::cout << "\n Senha correta" << std::endl;
    }else{
        std::cout << "\n Senha incorreta" << std::endl;

}}


int main() {
    
    std::string senha = "senhasecreta";
    std::string entrada;
    std::string hash = bcrypt::generateHash(senha);

    std::cout << "Hash: "<< hash << std::endl;
    std::cout << "Digite a senha: ";
    std::cin >> entrada;
    
    verificaentrada(entrada,hash);
    
}

