#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cout << "Usage: ./client SERVER_IP STUDENT_NAME\n";
        return 1;
    }

    const char* serverIP = argv[1];
    const char* studentName = argv[2];

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0) {
        std::cerr << "Error creating socket\n";
        return 1;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9001);

    if (inet_pton(AF_INET, serverIP, &serverAddress.sin_addr) <= 0) {
        std::cerr << "Invalid server IP address\n";
        close(clientSocket);
        return 1;
    }

    std::cout << "Connecting to server " << serverIP << "...\n";

    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) < 0) {
        std::cerr << "Connection failed!\n";
        close(clientSocket);
        return 1;
    }

    send(clientSocket, studentName, strlen(studentName), 0);

    std::cout << "Request sent by " << studentName << "\n";

    close(clientSocket);
    return 0;
}
