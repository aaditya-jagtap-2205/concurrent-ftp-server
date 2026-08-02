/**
 * ============================================================
 *  Concurrent FTP Server - Server Application
 * ============================================================
 *
 *  Author  : Aaditya Jagtap
 *  GitHub  : github.com/aaditya-jagtap-2205
 *
 *  Description:
 *      TCP-based file server that accepts multiple simultaneous
 *      client connections using process-based concurrency
 *      (fork). For every connected client, a child process is
 *      spawned to read the requested filename and stream the
 *      file's contents back over the socket.
 *
 *  Usage:
 *      ./server <port_no>
 *
 *  Example:
 *      ./server 9090
 *
 *  Protocol:
 *      Client -> Server : "<filename>\n"
 *      Server -> Client : "OK <file_size>\n" followed by the
 *                         raw file bytes, or "ERR\n" if the
 *                         requested file could not be opened.
 * ============================================================
 */

/* SERVER APPLICATION */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdbool.h>

#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void send_file_to_client(int client_socket, const char *filename)
{
	int fd = 0, bytes_read = 0;
	struct stat s_obj;
	char   buff[1024];
	char   header[64] = {'\0'};

	fd = open(filename, O_RDONLY);
	if(fd < 0)
	{
		/* Send error message to client */
		write(client_socket, "ERR\n", 4);
		return;
	}
	stat(filename, &s_obj);
	
	/* Header : OK 1700 */
	snprintf(header, sizeof(header), "OK %ld\n", (long)s_obj.st_size);

	/* Write header to client */
	write(client_socket, header, strlen(header));

	/* Send actual file contents to client */
	while((bytes_read = read(fd, buff, sizeof(buff))) > 0)
	{
		/* Send data to client */
		write(client_socket, buff, bytes_read);
	}
	close(fd);

}

/** 
 * Command Line Arguments
 *	./executable port_no
 */
int main(int argc, char *argv[])
{
	for(int i = 0; i < 2; i++)
	{
		if(argv[i] == NULL)
		{
			printf("err: insufficient number of command line arguments\n");
			printf("use: ./executable port_no\n");
			exit(0);
		}
		if(argc > 2)
		{
			printf("err: too many command line arguments\n");
			exit(0);
		}

	}

	int server_socket = 0, client_socket = 0;
	pid_t pid = 0;
	char filename[256] = {'\0'};

	struct sockaddr_in server_addr;
	struct sockaddr_in client_addr;

	socklen_t addrlen = sizeof(client_addr);
	/* Port number of Server */
	int PORT = atoi(argv[1]);	

	/* Step 1: Create TCP Socket */
	server_socket = socket(AF_INET, SOCK_STREAM, 0);
	if(server_socket < 0)
	{
		perror("err: unable to create a socket\n");
		return -1;
	}
	
	/* Step 2: Bind the socket */
	memset(&server_addr, 0, sizeof(server_addr));

	/* Initialise the structure */
	server_addr.sin_family      = AF_INET;
	server_addr.sin_port        = htons(PORT);
	server_addr.sin_addr.s_addr = INADDR_ANY;

	if(bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
	{
		perror("err: unable to bind th socket\n");
		close(server_socket);
		return -1;
	}

	/* Step 3: Listen for client connection */
	if(listen(server_socket, 11) == -1)
	{
		perror("err: server unable to listen client requests\n");
		close(server_socket);
		return -1;
	}

	/* Loop to accept multiple client requests */
	while(1)
	{
		/* Step 4: Accept the client requests */
		memset(&client_addr, 0, sizeof(client_addr));
		printf("Server waiting for client......\n");

		client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);
		if(client_socket < 0)
		{
			printf("err: unable to accept client request\n");
			continue;
		}
		
		printf("Client connected with IP: %s\n", inet_ntoa(client_addr.sin_addr));

		/* Step 5: Create new process to handle client request */
		pid = fork();
		if(pid < 0)
		{
			printf("err: unable to create client process\n");
			close(client_socket);
			continue;
		}
		/* New process gets created for client */
		if(pid == 0)
		{
			printf("New process gets created for client request\n");
			close(server_socket);

			int iRet = read(client_socket, filename, sizeof(filename));
			(void)iRet;

			/* Client sends "filename\n" - strip the trailing newline
			   before using it as a path, otherwise open() fails */
			char *newline_pos = strchr(filename, '\n');
			if(newline_pos != NULL)
			{
				*newline_pos = '\0';
			}

			printf("Requested filename by client: %s\n", filename);
	
			send_file_to_client(client_socket, filename);

			close(client_socket);
			printf("File Transfer Done and CLIENT disconnected\n");

			exit(0);
		}
		/* Parent process */
		else
		{
			close(client_socket);
		}

	} /* end of while */

	close(server_socket);
	return 0;
}
