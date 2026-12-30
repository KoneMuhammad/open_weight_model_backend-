#include <pthread.h>
#include <stdlib.h>
#include <sys/event.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>

int thread_buffer[4];

int make_thread() { pthread_create(&thread_buffer, NUlL, ); }

void read_socket() {
  int buffer_max_size = 6300000;
  int *out_socket_buffer = nmalloc(buffer_max_size);

  read(fd, out_socket_buffer, buffer_max_size);
}
