#ifndef SIMPLE_SERVER_H
#define SIMPLE_SERVER_H

#include "MatcherSystem.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cstdlib>

#pragma comment(lib, "ws2_32.lib")

class SimpleServer {
private:
    int port;
    std::string publicDir;
    MatcherSystem* system;

    std::string extractJsonField(const std::string& json, const std::string& field) {
        std::string target = "\"" + field + "\":\"";
        size_t pos = json.find(target);
        if (pos == std::string::npos) return "";
        pos += target.length();
        size_t end = json.find("\"", pos);
        if (end == std::string::npos) return "";
        return json.substr(pos, end - pos);
    }
    
    std::string getLastPathSegment(const std::string& path) {
        size_t lastSlash = path.rfind('/');
        if (lastSlash != std::string::npos && lastSlash + 1 < path.size()) {
            return path.substr(lastSlash + 1);
        }
        return "";
    }

    std::string readFullRequest(SOCKET sock) {
        std::string data;
        char buffer[4096];
        
        int bytesRead = recv(sock, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead <= 0) return "";
        buffer[bytesRead] = '\0';
        data.append(buffer, bytesRead);

        int contentLength = 0;
        std::string clHeader = "Content-Length: ";
        size_t clPos = data.find(clHeader);
        if (clPos == std::string::npos) {
            clHeader = "content-length: ";
            clPos = data.find(clHeader);
        }
        if (clPos != std::string::npos) {
            size_t valStart = clPos + clHeader.size();
            size_t valEnd = data.find("\r\n", valStart);
            if (valEnd != std::string::npos) {
                contentLength = std::atoi(data.substr(valStart, valEnd - valStart).c_str());
            }
        }

        size_t headerEnd = data.find("\r\n\r\n");
        if (headerEnd == std::string::npos) return data;
        
        size_t bodyStart = headerEnd + 4;
        int bodyReceived = (int)(data.size() - bodyStart);

        while (bodyReceived < contentLength) {
            bytesRead = recv(sock, buffer, sizeof(buffer) - 1, 0);
            if (bytesRead <= 0) break;
            buffer[bytesRead] = '\0';
            data.append(buffer, bytesRead);
            bodyReceived += bytesRead;
        }

        return data;
    }

    std::string getMimeType(const std::string& path) {
        if (path.find(".html") != std::string::npos) return "text/html; charset=utf-8";
        if (path.find(".css") != std::string::npos) return "text/css";
        if (path.find(".js") != std::string::npos) return "application/javascript";
        if (path.find(".png") != std::string::npos) return "image/png";
        if (path.find(".jpg") != std::string::npos) return "image/jpeg";
        return "text/plain";
    }

    void handleClient(SOCKET clientSocket) {
        std::string rawRequest = readFullRequest(clientSocket);
        if (rawRequest.empty()) return;

        std::istringstream stream(rawRequest);
        std::string method, path;
        stream >> method >> path;

        size_t bodyStart = rawRequest.find("\r\n\r\n");
        std::string body;
        if (bodyStart != std::string::npos) {
            body = rawRequest.substr(bodyStart + 4);
        }

        int statusCode = 200;
        std::string contentType = "text/html";
        std::string responseBody;

        if (method == "GET" && path == "/api/items") {
            contentType = "application/json";
            responseBody = system->getItemsJson();
        } else if (method == "GET" && path == "/api/matches") {
            contentType = "application/json";
            responseBody = system->getMatchesJson();
        } else if (method == "POST" && path == "/api/items/lost") {
            system->addLostItem(
                extractJsonField(body, "category"),
                extractJsonField(body, "description"),
                extractJsonField(body, "keywords"),
                extractJsonField(body, "studentName"),
                extractJsonField(body, "location"),
                extractJsonField(body, "date"),
                extractJsonField(body, "contact")
            );
            contentType = "application/json";
            responseBody = "{\"success\":true}";
        } else if (method == "POST" && path == "/api/items/found") {
            system->addFoundItem(
                extractJsonField(body, "category"),
                extractJsonField(body, "description"),
                extractJsonField(body, "keywords"),
                extractJsonField(body, "studentName"),
                extractJsonField(body, "location"),
                extractJsonField(body, "date"),
                extractJsonField(body, "contact")
            );
            contentType = "application/json";
            responseBody = "{\"success\":true}";
        } else if (method == "POST" && path.find("/api/items/edit/") == 0) {
            int id = std::atoi(getLastPathSegment(path).c_str());
            bool ok = system->editItem(id,
                extractJsonField(body, "category"),
                extractJsonField(body, "description"),
                extractJsonField(body, "keywords"),
                extractJsonField(body, "studentName"),
                extractJsonField(body, "location"),
                extractJsonField(body, "date"),
                extractJsonField(body, "contact")
            );
            contentType = "application/json";
            if (ok) responseBody = "{\"success\":true}";
            else { statusCode = 404; responseBody = "{\"error\":\"Item not found\"}"; }
        } else if (method == "POST" && path.find("/api/items/delete/") == 0) {
            statusCode = 403;
            contentType = "application/json";
            responseBody = "{\"error\":\"Deleting items via the web interface is disabled for security.\"}";
        } else {
            std::string filePath = publicDir;
            if (path == "/") filePath += "/index.html";
            else filePath += path;

            std::ifstream file(filePath.c_str(), std::ios::binary);
            if (file.is_open()) {
                std::ostringstream content;
                content << file.rdbuf();
                responseBody = content.str();
                contentType = getMimeType(filePath);
            } else {
                statusCode = 404;
                responseBody = "File not found";
            }
        }

        std::string statusText = (statusCode == 200) ? "OK" : "Not Found";
        std::ostringstream out;
        out << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
        out << "Content-Type: " << contentType << "\r\n";
        out << "Content-Length: " << responseBody.size() << "\r\n";
        out << "Access-Control-Allow-Origin: *\r\n";
        out << "Connection: close\r\n";
        out << "\r\n";
        out << responseBody;

        std::string responseStr = out.str();
        send(clientSocket, responseStr.c_str(), (int)responseStr.size(), 0);
    }

public:
    SimpleServer(int p, const std::string& pubDir, MatcherSystem* sys) 
        : port(p), publicDir(pubDir), system(sys) {}

    void start() {
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);

        SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        
        int optval = 1;
        setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&optval, sizeof(optval));

        sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        addr.sin_port = htons(port);

        if (bind(serverSocket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
            closesocket(serverSocket);
            WSACleanup();
            return;
        }

        listen(serverSocket, SOMAXCONN);

        while (true) {
            sockaddr_in clientAddr;
            int clientLen = sizeof(clientAddr);
            SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientLen);
            if (clientSocket == INVALID_SOCKET) continue;

            handleClient(clientSocket);
            closesocket(clientSocket);
        }

        closesocket(serverSocket);
        WSACleanup();
    }
};

#endif
