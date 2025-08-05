# Usa uma imagem base com o compilador g++ 13
FROM gcc:13

# Instala as dependências necessárias.
RUN apt-get update && apt-get install -y \
    libssl-dev \
    libmysqlcppconn-dev \
    cmake \
    make \
    wget \
    unzip \
    build-essential

# Define o diretório de trabalho dentro do container
WORKDIR /app

# Copia os arquivos da sua aplicação e da biblioteca
COPY main.cpp .
COPY Bcrypt.cpp/src/bcrypt.cpp .
COPY Bcrypt.cpp/src/blowfish.cpp .
COPY Bcrypt.cpp/src/node_blf.h .
COPY Bcrypt.cpp/src/openbsd.h .
COPY Bcrypt.cpp/include/bcrypt.h .
COPY database/DatabaseManager.cpp .
COPY database/DatabaseManager.h .

# Compila o seu programa, incluindo os arquivos da biblioteca, e linkando com o libssl e o MySQL
RUN g++ -o app main.cpp bcrypt.cpp blowfish.cpp DatabaseManager.cpp -lssl -lmysqlcppconn

# Define o comando que será executado quando o container for iniciado
CMD ["./app"]
