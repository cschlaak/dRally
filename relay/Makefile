Makefile = Makefile
#CC = clang
CC = gcc

ENET_DIR := ../enet
ENET_DEFINES := -DHAS_SOCKLEN_T -DHAS_POLL -DHAS_FCNTL -DHAS_GETADDRINFO -DHAS_GETNAMEINFO \
                -DHAS_INET_PTON -DHAS_INET_NTOP -DHAS_MSGHDR_FLAGS
SRCS := drrelay.c ../src/net_relay.c $(wildcard $(ENET_DIR)/*.c)

drrelay: $(SRCS) $(Makefile)
	$(CC) -s -O2 -o $@ $(SRCS) -I$(ENET_DIR)/include $(ENET_DEFINES)
