#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


int main(int argc, char** argv){

  int status, valread, clientFD;
  struct sockaddr_in servAddr;
  char* msg = "you gotta check yo ";
  char buffer[1024] = {0};
  char* servIP = argv[1]; 
  int port = atoi(argv[2]);
  
  
  // set this socket
  if ((clientFD = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket Error");
    exit(-1);
  }
  
  // set port and ipv4
  servAddr.sin_family = AF_INET;
  servAddr.sin_port = htons(port);

  // convert ip to binary form 
  
  if (inet_pton(AF_INET, servIP, &servAddr.sin_addr) < 0){
    perror("conversion error");
    exit(-1);
  }
  
  if ((status = connect(clientFD, (struct sockaddr*)&servAddr, sizeof(servAddr))) < 0){
  perror("\nConnection Failed \n");
  exit(-1);
  }
  
  send(clientFD, msg, strlen(msg), 0);
  printf("Message sent\n");
  valread = read(clientFD,buffer,1024-1);
  printf("%s\n", buffer);

  close(clientFD);
  exit(1);
}
