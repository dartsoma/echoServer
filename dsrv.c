#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#define MAX_LISTENS 5


int main(int argc, char** argv){

	int serverFD, newSocket; // two files are being made for the server socket and the client connection(s)
	ssize_t valread;
	struct sockaddr_in address;
	int opt = 1; // allows options to be used
	socklen_t addrlen = sizeof(address);
	char buffer[1024] = {0}; // sets the buffer to 0
	char* msg = "Can anyone hear me!";
        int port = atoi(argv[1]);

	// create the socket descriptor

	if((serverFD = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		perror("socket error");
		exit(-1);
	}
	
	// set up options
	if ((setsockopt(serverFD, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))){
		perror("option error");
		exit(-1);
	}
	// set address parameters
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(port);

	// bind to address

	if ((bind(serverFD, (struct sockaddr*)&address, sizeof(address))<0)) { 
		perror("binding error");
		exit(-1);
	}

	// inet_pton only used for writing to / for a specific IP to convert

	// listen up to max
	if (listen(serverFD, MAX_LISTENS) < 0 ){

		exit(-1);
	}

	// accept one
	if ((newSocket = accept(serverFD, (struct sockaddr*)&address, &addrlen))<0){
		perror("accepting error");
		exit(-1);

	}

	// write to the server
	valread = read(newSocket, buffer, 1024-1);
	printf("%s\n", buffer);
	send(newSocket, msg, strlen(msg), 0);
	printf("MessageSent\n");

	close(newSocket);

	close(serverFD);
	return 0;

	
}
