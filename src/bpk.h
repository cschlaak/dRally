#ifndef __BPK_H
#define __BPK_H

#include "drally.h"

int bpk_decode2_safe(__POINTER__ dst, size_t dst_size, __POINTER__ src, size_t src_size);
int bpk_decode4_safe(__DWORD__ size, __DWORD__ offset, __POINTER__ dst, __POINTER__ src, size_t src_size);

#endif