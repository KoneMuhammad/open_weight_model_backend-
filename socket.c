#include <errno.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/event.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>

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

  return bind(socket_descriptor, (struct sockaddr *)socket_in_memory,
              sizeof(socket_address));
}
void make_kqueue() { int queue_fd = kqueue(); }

struct kevent *make_kevent(int socket_fd) {
  struct kevent changelist = {socket_fd, EVFILT_READ, EV_ADD, 0, 0, NULL};
  struct kevent eventlist;

  struct kevent *kevent_arena = malloc(2 * sizeof(struct kevent));
  *kevent_arena = changelist;
  kevent_arena[1] = eventlist;

  return kevent_arena;
}

void setup_events(int kqueue_fd, struct kevent *kevent_ptr) {

  kevent(kqueue_fd, kevent_ptr, int nchanges, &kevent_ptr[1], int nevents,
         const struct timespec *timeout);
}
