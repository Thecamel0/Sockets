/************* INCLUDES **************/
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <unistd.h>
#include <cstring>

/************* NAMESPACES **************/
using namespace std;

/************* MACROS **************/
#define PORT 6543
#define DOMAIN AF_INET
#define TYPE SOCK_DGRAM
#define PROTOCOL 0

/************* STRUCTURE **************/
struct sockaddr_in ssock_addr;

/************* VARIABLES **************/
int check;
int counter;
int csocket;
char buffer[1024];
int reuse_addr_port = 1;

int main (int argc, char **argv)
{
    csocket = socket(DOMAIN, TYPE, PROTOCOL);
    cout << "CLIENT SOCKET IS INITIALIZED" << endl;

    //SOCKET CHARACTERISTICS 
    ssock_addr.sin_family = AF_INET;
    ssock_addr.sin_port = htons(PORT);
    ssock_addr.sin_addr.s_addr = inet_addr("192.160.0.1");

    check = connect(csocket, (struct sockaddr*)&ssock_addr, sizeof(ssock_addr));
    if (check < 0)
    {
        cerr << "CONNECT FAILED" << endl;
    }

    socklen_t ssock_addr_len = sizeof(ssock_addr);


    string message = "HELLO WORLD";
    ssize_t sent = sendto(csocket, message.c_str(), message.length(),0,(struct sockaddr*)&ssock_addr, ssock_addr_len);
    if (sent < 0)
    {
        cerr << "SENT FAILED" << endl;
        exit(EXIT_FAILURE);
    }

    while (true)
    {

        ssize_t received = recvfrom(csocket, buffer, sizeof(buffer),0, (struct sockaddr*)&ssock_addr, &ssock_addr_len);
        if (received > 0)
        {
            buffer[received] = '\0';
            cout << "Received:" << buffer << endl;
        }
        else
        {
            cerr << "RECEIVING FAILED" << endl;
            break;
        }  
    }

    close(csocket);
    return 0;
}