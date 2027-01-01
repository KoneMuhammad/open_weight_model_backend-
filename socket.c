#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>

int make_socket() {
  int socket_descriptor = socket(PF_INET, SOCK_STREAM, 0);

  struct sockaddr_in *socket_in_memory = malloc(sizeof(struct sockaddr_in));

  struct sockaddr_in socket_address = {
      .sin_family = AF_INET, .sin_port = 0, .sin_addr = {.s_addr = INADDR_ANY}};

  socket_in_memory[0] = socket_address;

  int result_from_bind =
      bind(socket_descriptor, (struct sockaddr *)socket_in_memory,
           sizeof(socket_address));

  free(socket_in_memory);

  connect(socket_descriptor, const struct sockaddr *, socklen_t);

  return socket_descriptor;
}
