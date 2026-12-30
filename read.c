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

void handle_socket_buffer() {
  int sockfd = bind_socket();

  int buffer_max_size = 6300000;
  int *out_buffer = malloc(buffer_max_size);
  while (1) {
    read(sockfd, out_buffer, buffer_max_size);
    out_buffer
    // parse that data from the outbuffer
    // sned to llammacpp as input
  }
}
