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
struct sockaddr_in ssock_addr; //SERVER SOCKET ADDRESS
struct sockaddr_in csock_addr; //CLIENT SOCKET ADDRESS

/************* VARIABLES **************/
int check;
int counter;
int ssocket; //SERVER SOCKET
char buffer[1024];
int reuse_addr_port = 1;  // 1 = ENABLE , 0 = DISABLES

int main (int argc, char **argv)
{
    ssocket = socket(DOMAIN, TYPE, PROTOCOL);
    cout << "SERVER SOCKET IS CREATED" << endl;

    //SERVER SOCKET CHARACHERTISTICS
    ssock_addr.sin_family = AF_INET; 
    ssock_addr.sin_port = htons(PORT);
    ssock_addr.sin_addr.s_addr = INADDR_ANY;

    setsockopt(ssocket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &reuse_addr_port, sizeof(reuse_addr_port));

    check = bind(ssocket,(struct sockaddr*)&ssock_addr, sizeof(ssock_addr));
    if (check < 0)
    {
        cerr << "BIND FAILED" << endl;
        exit(EXIT_FAILURE);
    }
    else
    {
        cout << "BIND SUCCESSFULLY" << endl;
    }

    socklen_t csock_addr_len = sizeof(csock_addr);

    cout << "SERVER IS LISTENING ON PORT:" << PORT << endl;

    //RECEiVING MESSATGES FROM CLIENT 
    ssize_t received = recvfrom(ssocket, buffer, sizeof(buffer), 0, (struct sockaddr*)&csock_addr, &csock_addr_len);

    if (received > 0)
    {
        buffer[received] = '\0';
        cout << "CLIENT MESSAGE:" << buffer << endl;
    

        while (true)
        {
            string send = "Message Number " + to_string(++counter) + ":" +(buffer);
            ssize_t sent = sendto(ssocket, send.c_str(), send.length(), 0, (struct sockaddr*)&csock_addr, csock_addr_len);
            if (sent < 0)
            {
                cerr << "SEND FAILED" << endl;
                break;
            }
            else
            {
            cout << "Sent: " << send << endl;
            }


            usleep(1000);
        
        }
    }

    close(ssocket);
    return 0;


    
}