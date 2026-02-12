#!/usr/bin/python

import os
import struct
import argparse

#BPK_FILE_NAME = "../STARTSCR.BPK"
BPK_FILE_NAME = "../ENGINE.BPA"

pos = 0
data = []
with open(BPK_FILE_NAME, "rb") as fbpk:
	data = fbpk.read()

def read_bits(n_bits):
	global pos
	a = int(pos/8);
	d = pos%8;
	n = int((n_bits+d+7)/8);

	rslt = 0;
	while n - 1 > 0:
		n = n - 1
		rslt |= data[a+n]<<(8*n-d);
		print(a+n)
	
	
	rslt |= data[a+n]>>d;

	# update position for next decryption
	pos += n_bits;

	# pick lowest n bits
	return rslt&~((-1)<<n_bits);

	
	
with open("out.data", "wb") as fout:
	n_bits = 9
	idx_max = 512
	idx = 0x101
	while True:
		word = read_bits(n_bits)
		print(f"{idx=}")
		print(f"{word=}")
		if word == 0x100:
			break
		if word == 0x101:
			n_bits = 9
			idx_max = 512
			idx = 0x101
		else:
			if idx != 0x101 and idx+1 >= idx_max and n_bits < 12:
				n_bits += 1
				idx_max = idx_max * 2
			idx += 1

