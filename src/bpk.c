 #include "drally.h"


typedef struct bitreader_s {
	__BYTE__ *		p;
	__UNSIGNED__ 	position;
	__DWORD__ 	size;
} bitreader_t;

static int bitread_w(bitreader_t * br, int n_bits, __WORD__ * result){
/*
	0        1        2        3
	11111111 11111111 11111111 11111111

	n_bits = 9
	76543210 -------8
*/

	int 		byte_offset, bit_offset, byte_count;
	__WORD__	rslt;

	if(br->size && br->position + n_bits > br->size*8) return 0;
	byte_offset = (int)(br->position/8);
	bit_offset = br->position%8;
	byte_count = (n_bits+bit_offset+7)/8;

	rslt = 0;
	while(--byte_count) rslt |= br->p[byte_offset+byte_count]<<(8*byte_count-bit_offset);
	
	rslt |= br->p[byte_offset+byte_count]>>bit_offset;
	br->position += n_bits;

	*result = rslt&~((-1)<<n_bits);
	return 1;
}



#define STACKSIZE 0x400
static __DWORD__ StackTop = 0;
static __BYTE__ Stack[STACKSIZE];

static void __bpk_stack(__BYTE__ A){

    if(StackTop == STACKSIZE){

        printf("[dRally.BPK] STACK IS FULL!\n");
    }

    Stack[StackTop++] = A;
}

static __BYTE__ popStack(){

    if(StackTop == 0){

        printf("[dRally.BPK] STACK IS EMPTY!\n");
    }

    return Stack[--StackTop];
}

static void __bpk_unstack(void (*cb)(__BYTE__)){ 
	
	if(cb)	while(StackTop) cb(popStack());
	else 	StackTop = 0;
}

// LZW dictionary: an entry is the string of entry prefix plus the byte suffix
static struct d_entry_s {
	__WORD__ 	prefix;
	__BYTE__ 	suffix;
} dictionary[0x1000];

static __BYTE__ ROR_BYTE(__BYTE__ b, int n){

    return (b>>(n&7))|(b<<(8-(n&7)));
}

static bitreader_t 	br;
static __DWORD__	idbits = 9;
static __WORD__ 	idmax = 0x200;
static __WORD__ 	prev_code = 0;
static __WORD__ 	w_tmp = 0;
static __WORD__		id = 0x102;
static __DWORD__ 	bytes_out_cnt = 0;
static __DWORD__ 	bytes_dcd_cnt = 0;
static __BYTE__ 	EOD = 0;

static __BYTE__ * 	s_dst;
static __DWORD__	s_size;
static __DWORD__ s_offset;

static void __bpk_out(__BYTE__ outb){
	
	if(bytes_dcd_cnt++ >= s_offset){

		if(!s_size||(bytes_out_cnt != s_size)){

			s_dst[bytes_out_cnt++] = ROR_BYTE(outb, 3);
		}
		else {

			EOD = 1;
		}
	}
}

static void ___bpk_resetdictionary(void){

	idbits = 9;
	idmax = 0x200;
	id = 0x101;
}
			
static __DWORD__ __bpk_decode4(__DWORD__ size, __DWORD__ offset, __POINTER__ dst, __POINTER__ src, __DWORD__ src_size){

    __WORD__	code;

	br.p = src;
	br.position = 0;
	br.size = src_size;
	s_dst = dst;
	s_offset = offset;
	s_size = size;

    __bpk_unstack(0);
	bytes_out_cnt = 0;
	bytes_dcd_cnt = 0;
	EOD = 0;
	___bpk_resetdictionary();

	// reset just for testing
	prev_code = 0;
	int i = 0;
	for (i = 0; i < 0x1000; i++) {
		dictionary[i].prefix = 0;
		dictionary[i].suffix = 0;
	}
	while(!EOD){

		if(!bitread_w(&br, idbits, &code)){
			printf("[dRally.BPK] encoded source ended before EOD\n");
			return 0;
		}

		if(code == 0x100) return bytes_out_cnt;
		if(code == 0x101){

			___bpk_resetdictionary();
		}
		else {

			dictionary[id].prefix = prev_code;
			dictionary[id].suffix = w_tmp&0xff;
			w_tmp = prev_code = code;

			// compression: a series of bytes is loaded for this single index
			while(w_tmp > 0xff){

				__bpk_stack(dictionary[w_tmp].suffix);
				w_tmp = dictionary[w_tmp].prefix;
			}

			__bpk_stack((dictionary[id].suffix = w_tmp&0xff));
			__bpk_unstack(&__bpk_out);

			// increase bitwidth
			// 9 bit for elements 0--512; 10 bit for 512--1024; 11 bit for 1024--2048; 12 bit for 2048--4096
			if((id++ != 0x101) && (id >= idmax)&&(idbits != 0xc)){
				idbits++;
				idmax <<= 1;
			}
		}
	}

	return bytes_out_cnt;
}

/*
	[size]		- max number of decoded bytes to copy, copy all if 0
	[offset]	- skip first [offset] of decoded bytes
	[dst]		- decoded destination pointer
	[src]		- encoded source pointer
	[dst_size]	- capacity of [dst] in bytes; decoding stops (silently, same as
				  bpk_decode4_safe reaching its own [size]) once this many bytes
				  have been written, however much more the encoded stream still
				  has to say. Pass the true capacity of the destination buffer,
				  never 0 for "unlimited" -- this is the safety net against a bigger-than-expected (e.g.
				  malformed or unusually large/incompressible) decoded payload
				  overflowing a fixed-size buffer.
*/
int bpk_decode2_safe(__POINTER__ dst, size_t dst_size, __POINTER__ src, size_t src_size){
	return (int)__bpk_decode4((__DWORD__)dst_size, 0, dst, src, (__DWORD__)src_size);
}

int bpk_decode4_safe(__DWORD__ size, __DWORD__ offset, __POINTER__ dst, __POINTER__ src, size_t src_size){
	return (int)__bpk_decode4(size, offset, dst, src, (__DWORD__)src_size);
}
