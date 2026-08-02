/**
 * ============================================================
 *  Concurrent FTP Server - Client Application
 * ============================================================
 *
 *  Author  : Aaditya Jagtap
 *  GitHub  : github.com/aaditya-jagtap-2205
 *
 *  Description:
 *      TCP client that connects to the Concurrent FTP Server,
 *      requests a file by name, and saves the received data
 *      to a local file under a name of the caller's choosing.
 *
 *  Usage:
 *      ./client <server_ip> <port_no> <requested_filename> <save_as_filename>
 *
 *  Example:
 *      ./client 127.0.0.1 9090 testfile.txt downloaded.txt
 *
 *  Protocol:
 *      Client -> Server : "<filename>\n"
 *      Server -> Client : "OK <file_size>\n" followed by the
 *                         raw file bytes, or "ERR\n" if the
 *                         requested file could not be opened.
 * ============================================================
 */

/* CLIENT APPLICATION */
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

int read_line(int sock, char *line, int max)
{
	int i = 0, n = 0;
	char ch = '\0';

	while(i < max - 1)
	{
		n = read(sock, &ch, 1);

		if(n < 0)
		{
			break;
		}

		line[i++] = ch;

		if(ch == '\n')
		{
			break;
		}


	} /* end of while */

	line[i] = '\0';

	return i;
}

/** 
 * Command Line Arguments
 *	./executable ip_addr port_no target_fname new_fname
 */
int main(int argc, char *argv[])
{
	for(int i = 0; i < 5; i++)
	{
		if(argv[i] == NULL)
		{
			printf("err: insufficient number of command line arguments\n");
			printf("use: ./executable ip_addr port_no target_fname new_fname\n");
			exit(0);
		}
		if(argc > 5)
		{
			printf("err: too many command line arguments\n");
			exit(0);
		}

	}

	/* Local varibles */
	int sockfd = 0, PORT = 0, iRet = 0; 
	char *ip = NULL, *filename = NULL, *out_filename = NULL;
	char header[64] = {'\0'};

	struct sockaddr_in server_addr;

	/* Store cmd args into variables */
	ip           = argv[1];
	PORT         = atoi(argv[2]);
	filename     = argv[3];
	out_filename = argv[4];

	/* Step 1: Create TCP Socket */
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if(sockfd < 0)
	{
		perror("err: unable to create a client socket\n");
		return -1;
	}

	/* Step 2: Connect with server */
	memset(&server_addr, 0, sizeof(server_addr));

	server_addr.sin_family = AF_INET;
	server_addr.sin_port   = htons(PORT);

	/* Convert IP addr to binary format */
	inet_pton(AF_INET, ip, &server_addr.sin_addr);

	if(connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
	{
		perror("err: unable to connect with server\n");
		close(sockfd);
		return -1;
	}

	/* Step 3: Sending filename to server */
	write(sockfd, filename, strlen(filename));
	write(sockfd, "\n", 1);
	
	/* Step 4: Read the header */
	iRet = read_line(sockfd, header, sizeof(header));

	if(iRet <= 0)
	{
		printf("err: server gets disconnected abnormally\n");
		close(sockfd);
		return -1;
	}

	long file_size = 0;

	if(strncmp(header, "ERR", 3) == 0)
	{
		printf("err: server could not find/open the requested file\n");
		close(sockfd);
		return -1;
	}

	sscanf(header, "OK %ld", &file_size);
	printf("File size: %ld\n", file_size);

	/* Step 5: Create new file */
	int out_fd = 0;
	
	out_fd = open(out_filename, O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if(out_fd < 0)
	{
		printf("err: unable to create downloaded file\n");
		return -1;
	}

	char buff[1024] = {'\0'};
	long recieved = 0, remaining = 0;
	int  n = 0, to_read = 0;

	while(recieved < file_size)
	{
		remaining = file_size - recieved;

		if(remaining > 1024)
		{	
			to_read = 1024;
		}
		else
		{
			to_read = remaining;
		}

		n = read(sockfd, buff, to_read);

		write(out_fd, buff, n);

		recieved = recieved + n;
	} /* end of while */

	close(out_fd);
	close(sockfd);

	if(recieved == file_size)
	{
		printf("Download complete\n");
		return 0;
	}
	else
	{
		printf("Download failed\n");
		return -1;
	}
}
