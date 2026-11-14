#include "drally.h"
#include "watcom106.h"


FILE * strupr_fopen(const char * file_name, const char * mode){

	char buffer[256];

	if(strlen(file_name) > 255){

		printf("[strupr_fopen] File name too long: (%s)\n", file_name);
		return (FILE *)0;
	}

	return fopen(strupr_watcom106(strcpy(buffer, file_name)), mode);
}

__DWORD__ GET_FILE_SIZE(const char * file_name){

	FILE * fd;
	__DWORD__ size;

	if(!(fd = strupr_fopen(file_name, "rb"))) return 0;

	fseek(fd, 0, SEEK_END);
	size = (__DWORD__)ftell(fd);
	fclose(fd);

	return size;
}

__DWORD__ MULSHIFT(__DWORD__ d0, __DWORD__ d1){

	__DWORD__ 	rslt, q_rslt;

	q_rslt = ((__QWORD__)d0*(__QWORD__)d1)>>0x10; 
	rslt = (d0>>0x10)*d1 + (d0&0xffff)*(d1>>0x10) + (((d0&0xffff)*(d1&0xffff))>>0x10);

	if(q_rslt != rslt) printf("MULSHIFT doesn't match\n");

	return rslt;
}

// Strips leading and trailing white space (the .INI readers).
void str_trim_inplace(char * s){

	int 	start, end;

	start = 0;
	while(isspace((unsigned char)s[start])) start++;

	end = (int)strlen(s);
	while((end > start)&&isspace((unsigned char)s[end-1])) end--;

	s[end] = 0;
	if(start) memmove(s, s+start, end-start+1);
}
