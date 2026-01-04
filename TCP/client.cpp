/************* INCLUDES **************/
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>
#include <signal.h>

/************* NAMESPACES **************/
using namespace std;

/************* MACROS **************/
#define DOMAIN AF_INET
#define TYPE SOCK_STREAM
#define PROTOCOL 0
#define PORT 6543
#define LOCALHOST "127.0.0.1"
#define NETWORK_IP "10.161.42.137"

/************* STRUCTURE **************/
struct sockaddr_in ssock_addr ;

/************* VARIABLES **************/
int check;
int csocket;
int counter = 0;
char buffer[1024];
int reuse_addr_port = 1;

/************* MAIN **************/

int main (int argc, char **argv)
{
    csocket = socket(DOMAIN,TYPE,PROTOCOL);
    if (csocket < 0)
    {
        cerr << "FAILED TO CREATE CLIENT SOCKET" << endl;
        exit(EXIT_FAILURE);
    }

    // SOCKET CHARACTERISTICS 
    ssock_addr.sin_family = AF_INET;
    ssock_addr.sin_port = htons(PORT);
    ssock_addr.sin_addr.s_addr = inet_addr(NETWORK_IP);

    socklen_t ssock_addr_len = sizeof(ssock_addr);
    check = connect(csocket,(struct sockaddr*)&ssock_addr, ssock_addr_len);
    if (check < 0)
    {
        cerr << "FAILED TO CONNECT" << endl;
        close(csocket);
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "CONNECTED TO SERVER" << endl;
    }

    string message = "HELLO WORLD";
    ssize_t sent = send(csocket, message.c_str(), message.length(),0);

    if (sent < 0)
    {
        cerr << "FAILED TO SEND MESSAGE" << endl;
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "MESSAGE SENT: "<< message << endl;
    }

    while (true)
    {
        ssize_t recieved = recv(csocket, buffer, sizeof(buffer),0);
        if (recieved < 0)
        {
            cerr << "NO MESSAGE WAS RECEIVED" <<endl;
            break;
        } 
        else if (recieved == 0)
        {
            cout << "SERVER DISCONNECTED" << endl;
            break;
        }
        else
        {
            buffer[recieved] = '\0';
            cout << "MESSAGE RECEIVED: " << buffer << endl;
        }
    }
    
    close(csocket);
    return 0 ;
}