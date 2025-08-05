#include <iostream>
#include <string>
#include "bcrypt.h"
#include "DatabaseManager.h"

#define DB_HOST "tcp://db:3306"
#define DB_USER "root"
#define DB_PASS "minhasenhadobanco"
#define DB_NAME "autenticacao_db"


int main() {
    DatabaseManager db_manager(DB_HOST, DB_USER, DB_PASS, DB_NAME);

    if (!db_manager.connect()) {
        std::cout << "Falha ao conectar ao banco de dados" << std::endl;
        return 1;
    }

    // Garante que a tabela de usuários exista
    if (!db_manager.criarTabelaUsuarios()) {
        return 1;
    }

    std::string usuario, senha, opcao;

    std::cout << "Selecione uma opção:" << std::endl;
    std::cout << "1. Registrar novo usuário" << std::endl;
    std::cout << "2. Fazer login" << std::endl;
    std::cout << "3. Deletar um usuário" << std::endl;
    std::cout << "Opção: ";
    std::cin >> opcao;

   
    if (opcao == "1") {
        std::cout << "Digite o nome de usuário: ";
        std::cin >> usuario;
        std::cout << "Digite a senha: ";
        std::cin >> senha;

        db_manager.registrarUsuario(usuario, senha);

    } else if (opcao == "2") {
        std::cout << "Digite o nome de usuário: ";
        std::cin >> usuario;
        std::cout << "Digite a senha: ";
        std::cin >> senha;

        db_manager.validarLogin(usuario, senha);

    } else if (opcao == "3"){
        std::cout << "Digite o nome de usuário: ";
        std::cin >> usuario;
        std::cout << "Digite a senha: ";
        std::cin >> senha;

        db_manager.deletarUsuario(usuario, senha);
    }

    else {
        std::cout << "Opção inválida." << std::endl;
    }
    
    return 0;
}
