
#include "DatabaseManager.h"
#include <iostream>
#include <cppconn/exception.h>
#include <cppconn/statement.h> 
#include <cppconn/prepared_statement.h> 
#include <cppconn/resultset.h> 
#include "bcrypt.h"

DatabaseManager::DatabaseManager(const std::string& host, const std::string& user,
                                 const std::string& password, const std::string& database)
    : host(host), user(user), password(password), database(database), driver(nullptr) {}

DatabaseManager::~DatabaseManager() {
    if (con && !con->isClosed()) {
        con->close();
    }
}

bool DatabaseManager::connect() {
    try {
        driver = get_driver_instance();
        con.reset(driver->connect(host, user, password));
        con->setSchema(database);
        std::cout << "Conexão com o banco de dados '" << database << "' estabelecida com sucesso!" << std::endl;
        return true;
    } catch (sql::SQLException &e) {
        std::cerr << "ERRO DE CONEXÃO: " << e.what() << std::endl;
        std::cerr << "SQLState: " << e.getSQLState() << std::endl;
        std::cerr << "Código de erro: " << e.getErrorCode() << std::endl;
        return false;
    }
}

bool DatabaseManager::criarTabelaUsuarios() {
    try {
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        stmt->execute("CREATE TABLE IF NOT EXISTS usuarios (id INT AUTO_INCREMENT PRIMARY KEY, usuario VARCHAR(50) UNIQUE, senha_hash VARCHAR(60))");
        std::cout << "Tabela 'usuarios' verificada/criada com sucesso." << std::endl;
        return true;
    } catch (sql::SQLException &e) {
        std::cerr << "ERRO AO CRIAR TABELA: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::registrarUsuario(const std::string& usuario, const std::string& senha) {
    try {
        std::string senha_hash = bcrypt::generateHash(senha);
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement("INSERT INTO usuarios (usuario, senha_hash) VALUES (?, ?)"));
        pstmt->setString(1, usuario);
        pstmt->setString(2, senha_hash);
        pstmt->execute();
        std::cout << "Usuário '" << usuario << "' registrado com sucesso." << std::endl;
        return true;
    } catch (sql::SQLException &e) {
        std::cerr << "ERRO AO REGISTRAR USUÁRIO: " << e.what() << std::endl;
        return false;
    }
}

bool DatabaseManager::deletarUsuario(const std::string& usuario, const std::string& senha) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt_select(con->prepareStatement("SELECT senha_hash FROM usuarios WHERE usuario = ?"));
        pstmt_select->setString(1, usuario);
        std::unique_ptr<sql::ResultSet> res(pstmt_select->executeQuery());

        if (res->next()) {
            std::string senha_hash_bd = res->getString("senha_hash");
            if (bcrypt::validatePassword(senha, senha_hash_bd) == 1) {
                std::unique_ptr<sql::PreparedStatement> pstmt_delete(con->prepareStatement("DELETE FROM usuarios WHERE usuario = ?"));
                pstmt_delete->setString(1, usuario);
                pstmt_delete->execute();
                std::cout << "Usuário '" << usuario << "' deletado com sucesso." << std::endl;
                return true;
            } else {
                std::cout << "Falha ao deletar: senha incorreta." << std::endl;
                return false;
            }
        } else {
            std::cout << "Falha ao deletar: usuário '" << usuario << "' não encontrado." << std::endl;
            return false;
        }
    } catch (sql::SQLException &e) {
        std::cerr << "ERRO AO DELETAR USUÁRIO: " << e.what() << std::endl;
        return false;
    }
}


bool DatabaseManager::validarLogin(const std::string& usuario, const std::string& senha) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(con->prepareStatement("SELECT senha_hash FROM usuarios WHERE usuario = ?"));
        pstmt->setString(1, usuario);
        std::unique_ptr<sql::ResultSet> res(pstmt->executeQuery());

        if (res->next()) {
            std::string senha_hash_bd = res->getString("senha_hash");
            if (bcrypt::validatePassword(senha, senha_hash_bd) == 1) {
                std::cout << "Login do usuário '" << usuario << "' bem-sucedido!" << std::endl;
                return true;
            } else {
                std::cout << "Login do usuário '" << usuario << "' falhou: senha incorreta." << std::endl;
                return false;
            }
        } else {
            std::cout << "Login do usuário '" << usuario << "' falhou: usuário não encontrado." << std::endl;
            return false;
        }
    } catch (sql::SQLException &e) {
        std::cerr << "ERRO NO LOGIN: " << e.what() << std::endl;
        return false;
    }
}

std::unique_ptr<sql::Connection>& DatabaseManager::getConnection() {
    return con;
}
