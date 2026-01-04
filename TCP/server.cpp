/************* INCLUDES **************/
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <unistd.h>
#include <string>

/************* NAMESPACES **************/
using namespace std;

/***********MACROS***********/
#define DOMAIN AF_INET
#define TYPE SOCK_STREAM
#define PROTOCOL 0
#define PORT 6543
#define IP "127.0.0.1"

/***********STRUCTURES***********/
struct sockaddr_in ssock_addr;
struct sockaddr_in csock_addr;

/***********VARIABLES***********/
int check;
int ssocket; // SERVER SOCKET
int csocket; // CLIENT SOCKET
int counter = 0;
char buffer[1024];
int reuse_addr_port = 1; // 1 - ENABLE , 0 - DISABLE

/***********MAIN***********/
int main (int argc, char **argv)
{
    ssocket = socket(DOMAIN, TYPE, PROTOCOL);
    if (ssocket < 0)
    {
        cerr << "FAILED TO CREATE A SERVER SOCKET" << endl;
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "SOCKET CREATED SUCCESSFULLY" << endl;
    }

    //SOCKET CHARACTERISTICS
    ssock_addr.sin_family = AF_INET;
    ssock_addr.sin_port = htons(PORT);
    ssock_addr.sin_addr.s_addr = INADDR_ANY;

    setsockopt(ssocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &reuse_addr_port, sizeof(reuse_addr_port));

    check = bind(ssocket,(struct sockaddr*)&ssock_addr, sizeof(ssock_addr));
    if (check < 0)
    {
        cerr << "FAILED TO BIND" << endl;
        exit(EXIT_FAILURE);
    }

    check = listen(ssocket,10);
    if (check < 0)
    {
        cerr << "FAILED TO LISTEN" << endl;
        close (ssocket); 
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "SOCKET IS LISTENING ..." << endl;
    }

    socklen_t ssock_addr_len = sizeof(ssock_addr);
    socklen_t csock_addr_len = sizeof(csock_addr);

    csocket = accept(ssocket, (struct sockaddr*)&csock_addr, &csock_addr_len);
    if (check < 0)
    {
        cerr << "FAILED TO ACCEPT" << endl;
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "ACCEPTING COMING REQUESTS ..." << endl;
        //cout << "ACCEPTING CONNECTION FROM " << inet_ntoa(csock_addr.sin_addr) << ":" << ntohs(csock_addr.sin_port) << endl;
    }

    ssize_t received = recv(csocket, buffer, sizeof(buffer),0);

    if (received > 0){
        buffer[received] = '\0';
        cout << "CLIENT MESSAGE:" << buffer << endl;

        while (true)
        {
            string send = "MESSAGE NUMBER " + to_string(++counter) + ": " + string(buffer);

            ssize_t sent = ::send(csocket,send.c_str(), send.length(),0);
            if (sent < 0)
            {
                cerr << "MESSAGE SENDING FAILED" << endl;
                break;
            }
            else
            {
                cout << "SENT: " << send << endl;
            }

            usleep(50000);  


        }

    }

    else if (received == 0)
    {
        cout << "CLIENT DISCONNECTED" << endl;
    }

    else 
    {
        cout << "FAILED TO RECEIVE MESSAGE" << endl;
    }
    
    close(csocket);
    close(ssocket);
    return 0;
}

