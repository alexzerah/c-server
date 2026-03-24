#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

int main(void)
{
  int server_fd;
  int client_fd;
  struct sockaddr_in addr;
  socklen_t addr_len;
  char buffer[BUFFER_SIZE];

  addr_len = sizeof(addr);

  /* 1) Create socket */
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0)
  {
    perror("socket");
    return (1);
  }

  /* 2) Bind to 127.0.0.1:8080 */
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
  {
    perror("bind");
    close(server_fd);
    return (1);
  }

  /* 3) Listen */
  if (listen(server_fd, 10) < 0)
  {
    perror("listen");
    close(server_fd);
    return (1);
  }

  printf("Server listening on 127.0.0.1:%d\n", PORT);

  /* 4) Accept client */
  client_fd = accept(server_fd, (struct sockaddr *)&addr, &addr_len);
  if (client_fd < 0)
  {
    perror("accept");
    close(server_fd);
    return (1);
  }
  printf("Client connected.\n");

  /* 5) Read HTTP request */
  int n = read(client_fd, buffer, BUFFER_SIZE - 1);
  if (n <= 0)
  {
    perror("read");
    close(client_fd);
    close(server_fd);
    return (1);
  }
  buffer[n] = '\0';
  printf("Requête reçue :\n%s\n", buffer);

  /* --- Mini parsing : on récupère juste la première ligne --- */

  char method[16], path[256];
  sscanf(buffer, "%15s %255s", method, path);
  printf("Méthode : %s\n", method);
  printf("Chemin  : %s\n", path);

  /* 6) Build HTTP response */
  const char *body = "Hello World";
  char response[512];

  sprintf(response,
          "HTTP/1.1 200 OK\r\n"
          "Content-Type: text/plain\r\n"
          "Content-Length: %ld\r\n"
          "\r\n"
          "%s",
          strlen(body),
          body);

  /* 7) Send response */
  write(client_fd, response, strlen(response));

  /* 8) Cleanup */
  close(client_fd);
  close(server_fd);

  return (0);
}
