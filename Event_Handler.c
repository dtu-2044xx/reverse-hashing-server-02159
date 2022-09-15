#include "messages.h"
#include <stdio.h>

int network_package_recieved1(char message[PACKET_REQUEST_SIZE]){
    
     printf("The client sent: %s\n", message);
    return 1;
}