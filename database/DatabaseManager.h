#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <memory>
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/connection.h>

class DatabaseManager {
private:
    std::unique_ptr<sql::Connection> con;
    sql::Driver* driver;
    const std::string host;
    const std::string user;
    const std::string password;
    const std::string database;

public:
    DatabaseManager(const std::string& host, const std::string& user,
                    const std::string& password, const std::string& database);

    ~DatabaseManager();

    bool connect();
    bool criarTabelaUsuarios();
    bool deletarUsuario(const std::string& usuario, const std::string& senha);
    bool registrarUsuario(const std::string& usuario, const std::string& senha);
    bool validarLogin(const std::string& usuario, const std::string& senha);
    std::unique_ptr<sql::Connection>& getConnection();
};

#endif // DATABASEMANAGER_H
