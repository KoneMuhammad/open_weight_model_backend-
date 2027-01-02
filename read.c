#include <netdb.h>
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

struct sockaddr {
  __uint8_t sa_len;      /* total length */
  sa_family_t sa_family; /* [XSI] address family */
  char sa_data[14];      /* [XSI] addr value */
};
int make_thread() { pthread_create(&thread_buffer, NUlL, ); }

void handle_socket_buffer() {
  int buffer_max_size = 6300000;
  int *out_buffer = malloc(buffer_max_size);
  while (1) {
    read(sockfd, out_buffer, buffer_max_size);
  }
}

int get_hugging_face_ip() {

  struct addrinfo *addrinfo_items;
  int result = getaddrinfo("huggingface.co", "https", NULL, &addrinfo_items);

  struct addrinfo matching_socket;
  do {
    if (addrinfo_items->ai_socktype == SOCK_STREAM &&
        (addrinfo_items->ai_family == PF_INET ||
         addrinfo_items->ai_family == PF_INET6)) {

      matching_socket = *addrinfo_items;
      break;

    } else {
      addrinfo_items = addrinfo_items->ai_next;
    }

  } while (addrinfo_items != NULL);

  connect(sockfd, const struct sockaddr *, socklen_t);
}
