#include "drally.h"
#include "watcom106.h"

#define NETWORK_INI_FILE_NAME		"NETWORK.INI"
#define NETWORK_INI_KEY_SERVER		"SERVER"
#define NETWORK_INI_KEY_PORT		"PORT"

#define NETWORK_DEFAULT_SERVER		"auto"
#define NETWORK_DEFAULT_PORT		8888


/*
	Reads the optional NETWORK.INI (next to the executable, like
	CDROM.INI) for network play: where the relay all players of
	a network game connect to runs (net_relay.c; see net_transport_connect()
	in net_transport.c for how SERVER is used).

		SERVER=auto                          default: the relay found on the
		                                     LAN, or else one started in this game
		SERVER=<host name or IPv4 address>   a relay elsewhere (internet games:
		                                     the hosting player's address)
		SERVER=localhost                     this machine's relay (started in this
		                                     game unless one runs here already)
		PORT=<UDP port>                      default 8888 (LAN discovery uses PORT+1)

	Blank lines and lines starting with '#' or ';' are ignored. A missing file
	or key keeps the default.
*/
void network_config_read(char * server, int server_size, int * port){

	FILE *	fd;
	char 	line[0x100];
	char 	key[0x100];
	char 	value[0x100];
	char *	eq;
	int 	n;

	snprintf(server, server_size, "%s", NETWORK_DEFAULT_SERVER);
	*port = NETWORK_DEFAULT_PORT;

	if(!(fd = strupr_fopen(NETWORK_INI_FILE_NAME, "rb"))) return;

	while(fgets(line, sizeof(line), fd)){

		str_trim_inplace(line);
		if((line[0] == 0)||(line[0] == '#')||(line[0] == ';')) continue;

		if((eq = strchr(line, '=')) == (char *)0) continue;

		*eq = 0;
		strcpy(key, line);
		strcpy(value, eq+1);
		str_trim_inplace(key);
		str_trim_inplace(value);
		strupr_watcom106(key);

		if((strcmp(key, NETWORK_INI_KEY_SERVER) == 0)&&(value[0] != 0)) snprintf(server, server_size, "%s", value);

		if(strcmp(key, NETWORK_INI_KEY_PORT) == 0){

			n = atoi(value);
			if((n > 0)&&(n < 0x10000)) *port = n;
			else printf("[%s] Invalid value \"%s\" for %s=, using %d instead.\n", NETWORK_INI_FILE_NAME, value, NETWORK_INI_KEY_PORT, *port);
		}
	}

	fclose(fd);
}
