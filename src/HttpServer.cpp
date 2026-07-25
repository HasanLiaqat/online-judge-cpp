// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: HttpServer.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Pure C++ HTTP server using Linux sockets.
// No external libraries. No Python. Nothing extra.
//
// Yeh index.html serve karta hai by default
// aur command.txt state.json ka bridge karta hai.
//
// RELATIONS:
// - Needs: HttpServer.h, string.h
// - Used by: main.cpp
// - Bridge files: command.txt, state.json
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "HttpServer.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
using namespace std;

HttpServer::HttpServer(int serverPort)
    {
        port = serverPort;
        serverSocket = -1;
        running = false;
    }

HttpServer::~HttpServer()
    {
        stop();
    }

String HttpServer::corsHeaders() const
    {
        return String("Access-Control-Allow-Origin: *\r\n""Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n""Access-Control-Allow-Headers: Content-Type\r\n");
    }

String HttpServer::readDiskFile(const String& filename) const
    {
        ifstream file(filename.toCStr(), std::ios::binary);

        if(!file.is_open())
        {
            return String("");
        }

        String result;
        char buffer[4096];

        while(true)
        {
            file.read(buffer, sizeof(buffer));
            int bytesRead = (int)file.gcount();

            if(bytesRead <= 0)
            {
                break;
            }

            for(int i=0; i<bytesRead; i++)
            {
                result.append(buffer[i]);
            }
        }

        file.close();
        return result;
    }

void HttpServer::writeDiskFile(const String& filename, const String& content) const
    {
        ofstream file(filename.toCStr());

        if(file.is_open())
        {
            file << content.toCStr();
            file.close();
        }
    }

String HttpServer::getContentType(const String& filename) const
    {
        if(filename.find(".html") != -1) 
        {
            return String("text/html; charset=utf-8");
        }
        if(filename.find(".css") != -1) 
        {
            return String("text/css");
        }
        if(filename.find(".js")   != -1) 
        {
            return String("application/javascript");
        }
        if(filename.find(".json") != -1) 
        {
            return String("application/json");
        }

        return String("text/plain");
    }

String HttpServer::extractMethod(const String& request) const
    {
        String method;

        for(int i=0; i<request.length(); i++)
        {
            if(request[i] == ' ')
            {
                break;
            }

            method.append(request[i]);
        }

        return method;
    }

String HttpServer::extractPath(const String& request) const
    {
        int firstSpace  = -1;
        int secondSpace = -1;

        for(int i=0; i<request.length(); i++)
        {
            if(request[i] == ' ')
            {
                if(firstSpace == -1)
                {
                    firstSpace = i;
                }
                
                else
                {
                    secondSpace = i;
                    break;
                }
            }
        }

        if((firstSpace == -1) || (secondSpace == -1))
        {
            return String("/");
        }

        return request.substring(firstSpace + 1, secondSpace - firstSpace - 1);
    }

String HttpServer::extractBody(const String& request) const
    {
        String sep("\r\n\r\n");
        int pos = request.find(sep);

        if(pos == -1)
        {
            return String("");
        }

        int bodyStart = pos + 4;

        if(bodyStart >= request.length())
        {
            return String("");
        }

        return request.substring(bodyStart, request.length() - bodyStart);
    }

String HttpServer::readRequest(int clientSocket) const
    {
        String result;
        char buffer[8192];

        while(true)
        {
            int bytesRead = recv(clientSocket,buffer, sizeof(buffer) - 1,  0);

            if(bytesRead <= 0)
            {
                break;
            }

            buffer[bytesRead] = '\0';

            for(int i=0; i<bytesRead; i++)
            {
                result.append(buffer[i]);
            }

            if(result.find("\r\n\r\n") != -1)
            {
                String clKey("Content-Length: ");
                int clPos = result.find(clKey);

                if(clPos != -1)
                {
                    int valStart = clPos + clKey.length();
                    String clStr;

                    for(int i=valStart; i<result.length(); i++)
                    {
                        if(result[i] == '\r' || result[i] == '\n')
                        {
                            break;
                        }

                        clStr.append(result[i]);
                    }

                    int contentLen = clStr.toInt();
                    int headerEnd = result.find(String("\r\n\r\n"));
                    int bodyLen = result.length() - headerEnd - 4;

                    if(bodyLen >= contentLen)
                    {
                        break;
                    }
                }
                else
                {
                    break;
                }
            }

            if(result.length() > 65536)
            {
                break;
            }
        }

        return result;
    }

void HttpServer::sendResponse(int  clientSocket,int statusCode,const String& contentType,const String& body) const
    {
        String statusText("OK");
        if(statusCode == 404) 
            statusText = String("Not Found");

        if(statusCode == 405) 
            statusText = String("Method Not Allowed");

        String response = String("HTTP/1.1 ")+ String::fromInt(statusCode)+ String(" ")
                        + statusText
                        + String("\r\nContent-Type: ")
                        + contentType
                        + String("\r\n")
                        + corsHeaders()
                        + String("Content-Length: ")
                        + String::fromInt(body.length())
                        + String("\r\nConnection: close\r\n\r\n")
                        + body;

        send(clientSocket,response.toCStr(), response.length(), 0);
    }

void HttpServer::serveFile(int clientSocket, const String& filename, const String& contentType) const
    {
        String content = readDiskFile(filename);

        if(content.isEmpty())
        {
            sendResponse(clientSocket,404,String("text/plain"),String("File not found: ") + filename);
            return;
        }

        sendResponse(clientSocket, 200, contentType, content);
    }

void HttpServer::handleClient(int clientSocket) const
    {
        String request = readRequest(clientSocket);

        if(request.isEmpty())
        {
            close(clientSocket);
            return;
        }

        String method = extractMethod(request);
        String path   = extractPath(request);

        // Handle OPTIONS preflight
        if(method == String("OPTIONS"))
        {
            String response = String("HTTP/1.1 200 OK\r\n")
                            + corsHeaders()
                            + String("Content-Length: 0\r\n\r\n");

            send(clientSocket,
                response.toCStr(),
                response.length(),
                0);

            close(clientSocket);
            return;
        }

        if(method == String("GET"))
        {
            // /state endpoint
            if(path == String("/state"))
            {
                String content = readDiskFile(String("state.json"));

                if(content.isEmpty())
                {
                    content = String("{\"screen\":\"login\"}");
                }

                sendResponse(clientSocket,
                            200,
                            String("application/json"),
                            content);

                close(clientSocket);
                return;
            }

            // Root — serve index.html
            if(path == String("/") || path.isEmpty())
            {
                serveFile(clientSocket,
                        String("index.html"),
                        String("text/html; charset=utf-8"));

                close(clientSocket);
                return;
            }

            // All other files
            String filename = path.substring(1, path.length() - 1);
            String ctype = getContentType(filename);

            serveFile(clientSocket, filename, ctype);

            close(clientSocket);
            return;
        }

        if(method == String("POST"))
        {
            if(path == String("/command"))
            {
                String body = extractBody(request);

                writeDiskFile(String("command.txt"), body);

                sendResponse(clientSocket,
                            200,
                            String("application/json"),
                            String("{\"status\":\"ok\"}"));

                close(clientSocket);
                return;
            }
        }

        sendResponse(clientSocket,
                    404,
                    String("text/plain"),
                    String("Not found"));

        close(clientSocket);
    }

void HttpServer::start()
    {
        serverSocket = socket(AF_INET, SOCK_STREAM, 0);

        if(serverSocket < 0)
        {
            std::cout << "[HTTP] Socket creation failed\n";
            return;
        }

        int opt = 1;
        setsockopt(serverSocket,
                SOL_SOCKET,
                SO_REUSEADDR,
                &opt,
                sizeof(opt));

        // the struct keyword is required in C++ to declare a variable of type struct sockaddr_in

        struct sockaddr_in address;
        memset(&address, 0, sizeof(address));
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);

        if(bind(serverSocket,
                (struct sockaddr*)&address,
                sizeof(address)) < 0)
        {
            cout << "[HTTP] Bind failed on port " << port << "\n";
            return;
        }

        listen(serverSocket, 10);

        running = true;

        cout << "[HTTP] Running at http://localhost:"
                << port << "\n";

        while(running)
        {
            struct sockaddr_in clientAddr;
            socklen_t addrLen = sizeof(clientAddr);

            int clientSocket = accept(serverSocket,
                                    (struct sockaddr*)&clientAddr,
                                    &addrLen);

            if(clientSocket < 0)
            {
                if(running) continue;
                break;
            }

            handleClient(clientSocket);
        }
    }

void HttpServer::stop()
    {
        running = false;

        if(serverSocket >= 0)
        {
            close(serverSocket);
            serverSocket = -1;
        }
    }