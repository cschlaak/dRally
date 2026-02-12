#!/usr/bin/python

import os
import argparse
import pathlib
from PIL import Image, ImagePalette

FILE_NAME_SIZE_BYTES = 13
FILE_SIZE_BYTES = 4

FAT_SIZE = 255 *17
BPA_DATA_OFFSET = FAT_SIZE  + 4

IMG_WIDTHS = {
	"APOGEE.BPK": 640,
	"ARMOR1.BPK": 96,
	"ARMOR2.BPK": 96,
	"ARMOR3.BPK": 96,
	"ARMOR4.BPK": 96,
	"ARROWS1D.BPK": 16,
	"BADSNAP.BPK": 256,
	"BADTIT.BPK": 440,
	"BASES4.BPK": 128,
	"BLACKTX1.BPK": 640,
	"BLACKTX2.BPK": 640,
	"CAMARO.BPK": 96,
	"CARBAS2.BPK": 96,
	"CARRES.BPK": 100,
	"CARNAME.BPK": 96,
	"CHATLIN1.BPK": 640,
	"CHOO2.BPK": 24,
	"CORN2A.BPK": 32,
	"CORN2B.BPK": 32,
	"CORN3A.BPK": 32,
	"CORN3B.BPK": 32,
	"CREDIT1.BPK": 640,
	"CREDIT2.BPK": 640,
	"CURSOR.BPK": 20,
	"DEALER1A.BPK": 96,
	"DEALER2B.BPK": 96,
	"DRUGDEAL.BPK": 104,
	"ENGI1.BPK": 96,
	"ENGI2.BPK": 96,
	"ENGI3.BPK": 96,
	"ENGI4.BPK": 96,
	"ENTERTX2.BPK": 640,
	"ESCBOX.BPK": 115,
	"EVENT_2.BPK": 104,
	"FACE01.BPK": 64,
	"FACE02.BPK": 64,
	"FACE03.BPK": 64,
	"FACE04.BPK": 64,
	"FACE05.BPK": 64,
	"FACE06.BPK": 64,
	"FACE07.BPK": 64,
	"FACE08.BPK": 64,
	"FACE09.BPK": 64,
	"FACE10.BPK": 64,
	"FACE11.BPK": 64,
	"FACE12.BPK": 64,
	"FACE13.BPK": 64,
	"FACE14.BPK": 64,
	"FACE15.BPK": 64,
	"FACE16.BPK": 64,
	"FACE17.BPK": 64,
	"FACE18.BPK": 64,
	"FACE19.BPK": 64,
	"FACE20.BPK": 64,
	"FACEARR1.BPK": 68,
	"FACESEL1.BPK": 68,
	"FACEXX.BPK": 64,
	"FAMETXT.BPK": 640,
	"F-BIG3A.BPK": 32,
	"F-BIG3B.BPK": 32,
	"F-BIG3D.BPK": 32,
	"F-MED1A.BPK": 9,
	"FRAMES.BPK": 320,
	"F-SMA3A.BPK": 16,
	"F-SMA3B.BPK": 16,
	"F-SMA3C.BPK": 16,
	"F-SMA3F.BPK": 16,
	"GTLOGO4.BPK": 640,
	"KUPLA.BPK": 96,
	"LICENCE3.BPK": 530,
	"LOTUS.BPK": 96,
	"MARKET1E.BPK": 96,
	"MAXI1F.BPK": 96,
	"MENUBG5.BPK": 640,
	"MP-RES.BPK": 489,
	"MSELETX1.BPK": 640,
	"MULSBG2.BPK": 184,
	"P-NAME.BPK": 101,
	"P-PIST.BPK": 53,
	"P-RANK.BPK": 31,
	"PICKUP.BPK": 96,
	"PLACING.BPK": 202,
	"PORSCHE.BPK": 96,
	"PREP4.BPK": 640,
	"PREPW1.BPK": 225,
	"PTS-EASY.BPK": 42,
	"PTS-HARD.BPK": 42,
	"PTS-MED.BPK": 42,
	"RACE-EAS.BPK": 272,
	"RACE-HAR.BPK": 272,
	"RACE-MED.BPK": 272,
	"RANK1C.BPK": 54,
	"RANKINF1.BPK": 31,
	"RANKINF2.BPK": 101,
	"RANKINF3.BPK": 53,
	"REAPER_X.BPK": 104,
	"RECOBAR.BPK": 640,
	"RECOTXT.BPK": 640,
	"REMEDY.BPK": 640,
	"RESUPOK1.BPK": 272,
	"SCENECAR.BPK": 96,
	"SEDAN.BPK": 96,
	"SHOPTXT1.BPK": 640,
	"SHOPTXT2.BPK": 640,
	"SLIDE01.BPK": 640,
	"SLIDE02.BPK": 640,
	"SLIDE03.BPK": 640,
	"SLIDE04.BPK": 640,
	"SLIDE05.BPK": 640,
	"SLIDCOP2.BPK": 294,
	"SLIDCUR3.BPK": 10,
	"SLIDMUS2.BPK": 172,
	"SPONS1B.BPK": 104,
	"STARTSCR.BPK": 640,
	"STATBAS7.BPK": 96,
	"STATPOP4.BPK": 20,
	"TIRE1.BPK": 96,
	"TIRE2.BPK": 96,
	"TIRE3.BPK": 96,
	"TIRE4.BPK": 96,
	"TRARR1.BPK": 16,
	"TSHAPE01.BPK": 360,
	"TSHAPE02.BPK": 360,
	"TSHAPE03.BPK": 360,
	"TSHAPE04.BPK": 360,
	"TSHAPE05.BPK": 360,
	"TSHAPE06.BPK": 360,
	"TSHAPE07.BPK": 360,
	"TSHAPE08.BPK": 360,
	"TSHAPE09.BPK": 360,
	"TSHAPE10.BPK": 360,
	"TSHAPE11.BPK": 360,
	"TSHAPE12.BPK": 360,
	"TSHAPE13.BPK": 360,
	"TSHAPE14.BPK": 360,
	"TSHAPE15.BPK": 360,
	"TSHAPE16.BPK": 360,
	"TSHAPE17.BPK": 360,
	"TSHAPE18.BPK": 360,
	"TSHAPE19.BPK": 360,
	"TRSNAP2M.BPK": 128,
	"VOLCUR2.BPK": 10,
	}
	

def rotate_byte(b, n):
	return ((b>>(n&7))|(b<<(8-(n&7))))&0xff
	
	
def read_bpa_file(filename):
	print(f"Reading {filename} ...")
	with open(filename, "rb") as fbpa:
		data = fbpa.read()
		
	return read_bpa(data)
	
		
def read_bpa(data):
	num_files = int.from_bytes(bytes(data[0:3]) + b'\x00', "little")
	print(f"{num_files} entries found.")
	
	file_offset = BPA_DATA_OFFSET
	idx = 4
	bpa = {}
	for _ in range(num_files):
		file_name = ""
		for i in range(FILE_NAME_SIZE_BYTES):
			file_name_byte = data[idx]
			idx += 1
			if file_name_byte != 0:
				file_name = file_name + chr(file_name_byte -(117 -(i*3)))
		file_size = int.from_bytes(bytes(data[idx:idx+FILE_SIZE_BYTES]), "little")
		idx += FILE_SIZE_BYTES
		bpa[file_name] = data[file_offset:file_offset+file_size]
		file_offset += file_size
		
	return bpa
	
	
def write_bpa_file(filename, bpa):
	print(f"Writing {filename} ...")
	with open(filename, "wb") as fbpa:
		fbpa.write(write_bpa(bpa))


def write_bpa(bpa):
	num_files = len(bpa.keys())
	print(f"{num_files} entries found.")
	
	res = []
	res += num_files.to_bytes(3, "little") + b'\x00'
	
	for name, data in bpa.items():
		for i in range(FILE_NAME_SIZE_BYTES):
			if i < len(name):
				res.append(ord(name[i]) + 117 - (i*3))
			else:
				res.append(0)
		res += len(data).to_bytes(FILE_SIZE_BYTES, "little")
		
	while len(res) < BPA_DATA_OFFSET:
		res.append(0)
	
	for data in bpa.values():
		res += data
		
	return bytes(res)
	
	
def decode_bpk(data):
	# decrypt and decompress
	pos = 0
	n_bits = 9
	idx_max = 0x200
	idx = 0x101
	
	decomp_dict = {}
	
	prev_word = 0
	tmp_word = 0
	
	res = []
	
	while True:
		word = read_bits(data, pos, n_bits)
		pos += n_bits;
		if word == 0x100:
			break
		if word == 0x101:
			n_bits = 9
			idx_max = 0x200
			idx = 0x101
		else:
			if idx not in decomp_dict:
				decomp_dict[idx] = {}
			decomp_dict[idx]["word"] = prev_word
			decomp_dict[idx]["byte"] = tmp_word&0xff
			tmp_word = prev_word = word
					
			stack = []
			# decompression (1 word --> a series of words)
			while tmp_word > 0xff:
				stack.append(rotate_byte(decomp_dict[tmp_word]["byte"], 3))
				tmp_word = decomp_dict[tmp_word]["word"]
			
			decomp_dict[idx]["byte"] = tmp_word&0xff
			stack.append(rotate_byte(decomp_dict[idx]["byte"], 3))
			
			res += reversed(stack)
			
			if idx != 0x101 and idx+1 >= idx_max and n_bits < 12:
				n_bits += 1
				idx_max = idx_max * 2
			idx += 1
			
	return bytes(res)
	

def read_bits(data, pos, n_bits):
	n_bytes = (n_bits+pos%8+7)//8

	bits = ""
	for i in range(n_bytes):
		bits = "{0:b}".format(data[pos//8+i]).zfill(8) + bits
	bits = bits[len(bits)-pos%8-n_bits:len(bits)-pos%8]
	
	return int(bits, 2)
	
	
def encode_bpk(data):
	# encrypt but we skip compression (easier)
	pos = 0
	n_bits = 9
	idx_max = 0x200
	idx = 0x101
	
	res = []
	
	for word in data:
		write_bits(res, rotate_byte(word, 5), pos, n_bits)
		pos += n_bits;
			
		if idx != 0x101 and idx+1 >= idx_max-1:
			write_bits(res, 0x101, pos, n_bits)
			pos += n_bits;
			idx = 0x101
		idx += 1
		
	write_bits(res, 0x100, pos, n_bits)
			
	return bytes(res)
	
	
def write_bits(data, val, pos, n_bits):
	n_bytes = (n_bits+pos%8+7)//8

	bits = "{0:b}".format(val).zfill(n_bits)
	bits = bits.ljust(len(bits) + pos%8, "0").zfill(n_bytes * 8)
	for i in range(n_bytes):
		if len(data) <= pos//8+i:
			data.append(0)
		data[pos//8+i] |= int(bits[(n_bytes-i-1)*8:(n_bytes-i-1)*8+8], 2)
		
		
def decode_pal(data):
	pal = []
	for i in range(0, len(data), 3):
		print({"r": data[i]*4, "g": data[i+1]*4, "b": data[i+2]*4})
		#pal.append({"r": data[i]*4, "g": data[i+1]*4, "b": data[i+2]*4})
		#val = data[i]*4 * 256 * 256 + data[i+1]*4 * 256 + data[i+2]*4
		#pal.append(val)
		pal.append(data[i]*4)
		pal.append(data[i+1]*4)
		pal.append(data[i+2]*4)
	#TODO do not cut off palette
	return ImagePalette.ImagePalette(mode = "RGB", palette = pal[:256])
	
def extract(filename):
	output_dir = pathlib.Path(filename.name + "_dir")
	output_dir.mkdir(exist_ok = True)

	bpa = read_bpa_file(filename)
	print(bpa.keys())

	palettes = {}
	for name, data in bpa.items():
		if name.endswith("PAL"):
			print(name)
			palettes[name] = decode_pal(data)

	for name, data in bpa.items():
		if name.endswith("BPK") and name.lower() not in ["repaani.bpk", "contani.bpk", "frames.bpk"]:
			decoded = decode_bpk(data)
			with open(output_dir / f"{name}.data", "wb") as fout:
				fout.write(decoded)
				
			if name in IMG_WIDTHS:
				img = Image.frombytes("L", (IMG_WIDTHS[name], len(decoded)//IMG_WIDTHS[name]), decoded)
				if len(decoded) % IMG_WIDTHS[name] != 0:
					print(f"warning: {name} seems to be broken")
				for pal_name, pal_vals in palettes.items():
					img.putpalette(pal_vals)
					img.save(output_dir / f"{name}{pal_name}.gif")
				#imgbytes = Image.open(output_dir / f"{name}.gif").convert('L').tobytes()
				#assert decoded == imgbytes
			else:
				for val in range(2, 640):
					if len(decoded) % val == 0:
						try:
							img = Image.frombytes("L", (val, len(decoded)//val), decoded)
							img.save(output_dir / f"{name}{val}.gif")
						except Exception as e:
							print(e)
							pass
	

def pack(filename, directory):	
	bpa = read_bpa_file(filename)
	print(bpa.keys())

	for name, data in bpa.items():
		gif = directory / f"{name}.gif"
		if gif.exists():
			imgbytes = Image.open(gif).convert('L').tobytes()
			data = encode_bpk(imgbytes)
			bpa[name] = data
	
	write_bpa_file(f"{filename.name}.new", bpa)

def main(args):
	if args.extract:
		extract(pathlib.Path(args.file))
	if args.pack:
		pack(pathlib.Path(args.file), pathlib.Path(args.dir))
	
if __name__ == "__main__":
	parser = argparse.ArgumentParser(description='extract files from BPA archives')
	parser.add_argument('-f', '--file')
	parser.add_argument('-d', '--dir')
	group = parser.add_mutually_exclusive_group(required=True)
	group.add_argument('-e', '--extract', action='store_true')
	group.add_argument('-p', '--pack', action='store_true')
	main(parser.parse_args())
