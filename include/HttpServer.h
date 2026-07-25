// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// file: HttpServer.h
// 
// This class handles all HTTP communication.
// basically you could say the gateway between the browser and our C++ backend. ( i did python before but you reject the idea it was si cool)
// Browser se requests aati hain, yeh class
// unhe handle karta hai :: files serve karta hai
// aur command.txt / state.json se bridge karta hai.
// state.json functionality  is not that understandable to me but ill try to understand for demo 
//
// Server.cpp se bilkul alag hai — Server.cpp
// ki koi bhi line change nahi hui.
//
// RELATIONS:
// - Needs: string.h
// - Used by: main.cpp only
// - Reads: state.json (to send to browser)
// - Writes: command.txt (from browser requests)
// - Serves: all HTML, CSS, JS files
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include "string.h"
#include <netinet/in.h>

class HttpServer
{
    private:

        int port;
        int serverSocket;
        bool running;

        // *****************
        // Read full http request from client 
        // *****************
        String readRequest(int clientSocket) const;

        // *****************
        // Send http response back to client through terminal
        // *****************
        void sendResponse(int clientSocket,int statusCode,const String& contentType, const String& body) const;

        // *****************
        // Send a file from disk to client
        // *****************
        void serveFile(int clientSocket,const String& filename, const String& contentType) const;

        // *****************
        // Read a real disk file into a String
        // *****************
        String readDiskFile(const String& filename) const;

        // *****************
        // Write a String to a real disk file
        // *****************
        void writeDiskFile(const String& filename,const String& content) const;

        // *****************
        // Figure out content type from file extension
        // *****************
        String getContentType(const String& filename) const;

        // *****************
        // Extract request path from HTTP request
        // *****************
        String extractPath(const String& request) const;

        // *****************
        // Extract HTTP method from request
        // *****************
        String extractMethod(const String& request) const;

        // *****************
        // Extract body from POST request
        // ****************
        String extractBody(const String& request) const;

        // *****************
        // Handle one client connection
        // *****************
        void handleClient(int clientSocket)const;

        // *****************
        // CORS headers string
        // *****************
        String corsHeaders() const;

    public:

        HttpServer(int serverPort);
        ~HttpServer();

        // Main work is relatd to this part below
        // Start listening  runs in a loop
        // main.cpp calls this in a separate thread
        // *****************
        void start();

        // *****************
        // Stop the server
        // *****************
        void stop();
};

#endif