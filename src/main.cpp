//Muhammad Ahmed Waseem 25i-2037, Hassan Liaqat 25i-2138, Ezaan Athar 25i-2121
// Instructor : Miss Sana Aurangzeb
// TA : Rayyan , Zaeem

// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// FILE: main.cpp
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>
// Entry point of the whole system.
// HttpServer ek thread mein chalta hai browser
// requests handle karne ke liye.
// Server main loop mein chalta hai command.txt
// padhne aur state.json likhne ke liye.
//
// Sirf ek command: ./OnlineJudge
// Phir browser mein: http://localhost:8080
//
// RELATIONS:
// - Creates: VFS, Auth, Judge, ProblemBank, Server, HttpServer
// <<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>

#include "string.h"
#include "VFS.h"
#include "Auth.h"
#include "Judge.h"
#include "ProblemBank.h"
#include "Server.h"
#include "HttpServer.h"
#include <iostream>
#include <pthread.h> // purpose of this library is to use pthread_create for running HttpServer in a separate thread

using namespace std;

// *****************
// Thread function — runs HttpServer in background
// *****************
void* httpThread(void* arg)
{
    HttpServer* hs = (HttpServer*)arg;
    (*hs).start();
    return nullptr;
}

int main()
{
    cout << " <<<<>>>>>Starting Online Judge System<<<<<>>>>>>>\n\t Made by: \n\tMuhammad Ahmed Waseem 25i-2037\n\tHassan Liaqat 25i-2138\n\tEzaan Athar 25i-2121\n\n";

    // Step 1 VFS first, everything depends on it
    VFS vfs;

    // Step 2 seed problems into VFS
    ProblemBank bank(&vfs);
    bank.initialize();

    // Step 3 auth needs VFS
    Auth auth(&vfs);

    // Step 4 judge needs VFS
    Judge judge(&vfs);

    // Step 5 server needs everything
    Server server(&vfs, &auth, &judge);

    // Step 6 httpServer on port 8080
    HttpServer httpServer(8080);

    // Step 7 start HttpServer in background thread
    pthread_t tid;
    pthread_create(&tid, nullptr, httpThread, &httpServer);

    cout << "Open browser at: http://localhost:8080\n";
    cout << "Press Ctrl+C to stop\n <<<<<<<>>>>>>>\n";

    // Step 8 server runs here forever
    server.start();

    // Cleanup when server stops
    httpServer.stop();
    pthread_join(tid, nullptr);

    return 0;
    
}






















// 
// ONLINE JUDGE — FAST-NUCES Islamabad | OOP Spring 2026
// 
// Muhammad Ahmed Waseem 25i-2037 (Ahm._.eed)
// Hassan Liaqat 25i-2138
// Ezaan Athar 25i-2121
// Instructor : Miss Sana Aurangzeb
//TA: Zaeem and Rayyan

// <<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>
//
// SYSTEM OVERVIEW:
// Ek online judge platform — users problems solve karte hain aur
// contests mein compete karte hain. Sab kuch custom VFS ke upar
// bana hai. Frontend HTML/CSS/JS hai jo ek custom HTTP server se
// connect hota hai jo hum ne raw POSIX sockets se khud banaya hai.
//
// 
// HOW FRONTEND CONNECTS TO C++ BACKEND (POSIX Socket Approach):

// Hum ne koi framework (Crow, Boost) use nahi kiya. Khud HTTP
// server banaya hai Linux POSIX socket API se:
//
//   socket() → TCP socket banao
//   bind()   → port 8080 se attach karo
//   listen() → incoming connections ke liye ready ho jao
//   accept() → browser ki request accept karo
//
// Browser aur C++ ke darmiyan do files bridge ka kaam karti hain:
//   command.txt → browser yahan action likhta hai (login, submit)
//   state.json  → C++ yahan result likhta hai, browser read karta hai
//
// 
// FILE RELATIONSHIPS (Kaun sa file kisse use karta hai):
// 
//
//  main.cpp → VFS, ProblemBank, Auth, Judge, Server, HttpServer
//  Server   → Auth, Judge, VFS, Contest, Leaderboard
//  Auth     → VFS, User
//  Judge    → VFS, Submission
//  Contest  → DynamicArray, Leaderboard
//  Problem  → DynamicArray<TestCase>
//  VFS      → VFSNode (tree structure — linked nodes)
//
// 
// OOP FOUR PILLARS:
// 
//
//  ENCAPSULATION  : Sab data private hai — User, Contest, Problem
//                   sirf getters/setters se accessible hain
//
//  ABSTRACTION    : Serializable.h — pure virtual serialize() /
//                   deserialize() — jo bhi VFS mein save hota hai
//                   yeh interface follow karta hai
//
//  INHERITANCE    : Serializable → VFSObject → User
//                                            → Contest
//                                            → Problem
//                                            → Submission
//                                            → TestCase
//
//  POLYMORPHISM   : Server mein Serializable* pointers use hote
//                   hain — serialize() runtime pe correct class
//                   ka behavior call karta hai
//
// 
// DATA STRUCTURES (Teen required structures):
// 
//
//  1. String         char array wrapper, std::string ka replacement
//  2. DynamicArray   template resizable array, std::vector replacement
//  3. VFSNode Tree   custom linked tree (file system structure)
//
// 
// RECURSION (Kahan use hua):
// 
//  - VFS::deleteDirectory()  recursively deletes all children
//  - VFS::findNode()         recursively searches the tree
//
// 
// SORTING (Kahan use hua):
// 
//  - Leaderboard::bubbleSort()  scores ko descending order mein
//    sort karta hai har update ke baad. Adjacent elements compare
//    karo, galat order mein hain toh swap karo. O(n^2) complexity.
//
// 
// PERSISTENCE FLOW:
// 
//  Register → User serialize → VFS → disk (vfs_storage/users/)
//  Submit   → Judge evaluate → Submission → VFS → disk
//  Contest  → Contest serialize → VFS → disk (vfs_storage/contests/)
//  Restart  → VFS loads from disk → sab data wapis aa jata hai
// ================================================================

//rm -f vfs_storage/users/*.txt
//rm -f vfs_storage/submissions/*.txt
//rm -f vfs_storage/contests/*.txt
//rm -f vfs_storage/problems/*.txt
//rm -f state.json
//rm -f command.txt
//rm -f a
//rm -f temp/*

// make clean
// make
// ./OnlineJudge
