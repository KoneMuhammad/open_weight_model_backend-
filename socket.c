#include <errno.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/event.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>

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

  return result_from_bind;
}
int make_kqueue() { return kqueue(); }

void poll_socket_kernel_buffer(int kqueue_fd, struct kevent *kevent_arena,
                               struct timespec timeout) {

  kevent(kqueue_fd, kevent_arena, 1, &kevent_arena[1], 1, &timeout);
}

struct kevent *prepare_args_for_kevent(int socket_fd) {

  struct kevent *kevent_arena = malloc(2 * sizeof(struct kevent));

  int five_milliseconds = 5000000;
  struct kevent changelist = {socket_fd, EVFILT_READ, EV_ADD, 0, 0, NULL};
  struct kevent eventlist;
  struct timespec timeout = {.tv_sec = 0, .tv_nsec = five_milliseconds};

  *kevent_arena = changelist;
  kevent_arena[1] = eventlist;

  int kqueue_fd = make_kqueue();

  poll_socket_kernel_buffer(kqueue_fd, kevent_arena, timeout);

  return kevent_arena;
}
