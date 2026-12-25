#include <errno.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>

int create_socket() {
  int socket_descriptor;
  socket_descriptor = socket(PF_INET, SOCK_DGRAM, 0);
  return socket_descriptor;
}
int bind_socket() {
  struct sockaddr_in socket_address = {
      .sin_family = AF_INET, .sin_port = 0, .sin_addr = {.s_addr = INADDR_ANY}};
  int socket_descriptor = create_socket();
  struct sockaddr_in *socket_in_memory = malloc(sizeof(struct sockaddr_in));
  socket_in_memory[0] = socket_address;

  return bind(socket_descriptor, socket_in_memory, sizeof(socket_address));
}
void handle_bind_error() {
  int bind_outcome = bind_socket();
  if (bind_outcome == 0) {

  } else {
  }
}
