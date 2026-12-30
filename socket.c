#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>

int make_socket() { return socket(PF_INET, SOCK_DGRAM, 0); }

int bind_socket() {
  struct sockaddr_in *socket_in_memory = malloc(sizeof(struct sockaddr_in));

  struct sockaddr_in socket_address = {
      .sin_family = AF_INET, .sin_port = 0, .sin_addr = {.s_addr = INADDR_ANY}};

  socket_in_memory[0] = socket_address;

  int socket_descriptor = make_socket();

  int result_from_bind =
      bind(socket_descriptor, (struct sockaddr *)socket_in_memory,
           sizeof(socket_address));

  free(socket_in_memory);

  return socket_descriptor;
}
