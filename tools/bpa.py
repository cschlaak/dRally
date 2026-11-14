#!/usr/bin/python

import json
import struct
import re
import argparse
import pathlib
import importlib
import os
try:
	Image = importlib.import_module("PIL.Image")
except ImportError:
	Image = None

FILE_NAME_SIZE_BYTES = 13
FILE_SIZE_BYTES = 4

FAT_SIZE = 255 *17
BPA_DATA_OFFSET = FAT_SIZE  + 4

IMG_WIDTHS = {
	"15X150.BPK": 15,
	"15X150_2.BPK": 15,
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
	"BLOWI.BPK": 16,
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
	"LIC-LIN1.BPK": 365,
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
	"SIGNLINE.BPK": 136,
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

ARCHIVE_WIDTH_OVERRIDES = {
	"ENGINE.BPA": {
		# Car spin strips used during races: 40*40*96 bytes.
		"KUPLA.BPK": 40,
		"PICKUP.BPK": 40,
		"SEDAN.BPK": 40,
		"CAMARO.BPK": 40,
		"PORCHE.BPK": 40,
		"LOTUS.BPK": 40,
		"SPECIAL.BPK": 40,
		"KUPLA-S.BPK": 40,
		"PICKUP-S.BPK": 40,
		"SEDAN-S.BPK": 40,
		"CAMARO-S.BPK": 40,
		"PORCHE-S.BPK": 40,
		"LOTUS-S.BPK": 40,

		"MINES1A.BPK": 8,
		"FLAME1.BPK": 8,
		"FLAME2.BPK": 8,
		"FLAME3.BPK": 8,
		"FLAME4.BPK": 8,
		"FLAME5.BPK": 8,
		"FLAME6.BPK": 8,
		"SHOTS.BPK": 8,
		"OBSTACLE.BPK": 16,
		"OBST_REV.BPK": 16,
		"PEDESTR.BPK": 16,
		"SPLAT3.BPK": 16,
		"SPLAT4.BPK": 16,
		"ROCKET1.BPK": 16,
		"ROCKET2.BPK": 16,
		"BURN1A.BPK": 16,
		"SMOKE.BPK": 8,

		"GEN-LAM.BPK": 80,
		"GEN-FLA.BPK": 80,
		"GEN-MES.BPK": 0xcc,
		"KEYCOM3.BPK": 320,
		"INFO2.BPK": 320,
	},
	"IBFILES.BPA": {
		"RASTI1.BPK": 64,     # 64x32 death-cross overlay
		"GOALNUM2.BPK": 22,   # 22x28 finish flag
		"SIDEBOM1.BPK": 8,    # 8x6 mine-slot icon
		"DAMSLID.BPK": 64,    # 64x9 opponent damage bar
		"POSNUM2.BPK": 16,    # 16x16, unused/dead asset (no blit site) -- kept for completeness
		# track_section_map (panel background): assembled by the game from 4
		# byte-offset pieces within this one stream (see
		# race_track_section_map_decode_scaled() in race_assets_load.c), not
		# N equal frames -- treating it as one flat 64-wide image (rather
		# than ARCHIVE_FRAME_LAYOUTS) still scales it correctly as a whole,
		# since that offset math scales uniformly with the whole blob.
		"BOARDS.BPK": 64,
	},
}

ARCHIVE_FRAME_LAYOUTS = {
	"ENGINE.BPA": {
		"KUPLA.BPK": (40, 40, 96),
		"PICKUP.BPK": (40, 40, 96),
		"SEDAN.BPK": (40, 40, 96),
		"CAMARO.BPK": (40, 40, 96),
		"PORCHE.BPK": (40, 40, 96),
		"LOTUS.BPK": (40, 40, 96),
		"SPECIAL.BPK": (40, 40, 96),
		"KUPLA-S.BPK": (40, 40, 96),
		"PICKUP-S.BPK": (40, 40, 96),
		"SEDAN-S.BPK": (40, 40, 96),
		"CAMARO-S.BPK": (40, 40, 96),
		"PORCHE-S.BPK": (40, 40, 96),
		"LOTUS-S.BPK": (40, 40, 96),
		"MINES1A.BPK": (8, 8, 5),
		"BLOWI.BPK": (16, 16, 6),
		"FLAME1.BPK": (8, 8, 48),
		"FLAME2.BPK": (8, 8, 48),
		"FLAME3.BPK": (8, 8, 48),
		"FLAME4.BPK": (8, 8, 48),
		"FLAME5.BPK": (8, 8, 48),
		"FLAME6.BPK": (8, 8, 48),
		"SHOTS.BPK": (8, 8, 18),
		"OBSTACLE.BPK": (16, 16, 8),
		"OBST_REV.BPK": (16, 16, 8),
		"PEDESTR.BPK": (16, 16, 36),
		"SPLAT3.BPK": (16, 16, 8),
		"SPLAT4.BPK": (16, 16, 8),
		"ROCKET1.BPK": (16, 16, 24),
		"ROCKET2.BPK": (16, 16, 24),
		"BURN1A.BPK": (16, 16, 8),
		"SMOKE.BPK": (8, 8, 3),
		"GEN-LAM.BPK": (80, 60, 3),
		"GEN-FLA.BPK": (80, 60, 64),
	},
	"IBFILES.BPA": {
		"BIGNUM6.BPK": (8, 10, 10),     # lap-count digit sprites 0-9 (an unused 11th frame on disk is never read by the game)
		"OWN-NUM1.BPK": (32, 32, 22),   # own-car scrolling position-number strip
		"OTH-NUM1.BPK": (24, 24, 22),   # other-cars scrolling position-number strip
		# DAM-*.BPK: 6-frame (64x21) damage-preview strip, repeated 4x back
		# to back (one copy per racer slot -- see hud_health_strip's
		# 0x1f80*MY_CAR_IDX offset in race_assets_load.c); 24 total frames
		# captures the whole file, not just the first copy.
		"DAM-KUP.BPK": (64, 21, 24),
		"DAM-PIC.BPK": (64, 21, 24),
		"DAM-SED.BPK": (64, 21, 24),
		"DAM-CAM.BPK": (64, 21, 24),
		"DAM-POR.BPK": (64, 21, 24),
		"DAM-LOT.BPK": (64, 21, 24),
		# 8 blocks of 64x32 (4 car slots x 2 has-weapons groups -- see
		# hud_car_damage_strip's 0x800*MY_CAR_IDX[+0x2000] offset).
		"SMALLBAR.BPK": (64, 32, 8),
		# Classic-only (see SCALE_EXCLUDED_BPK_NAMES) -- included here just
		# so this entry can still be viewed/extracted like any other image.
		"SMALFO4A.BPK": (6, 6, 64),
	},
}

ARCHIVE_NON_VISUAL_BPK = {
	"MENU.BPA": {
		"CHATTEXT.BPK",
	},
}

REPAANI_FRAME_SIZES = [
	0x5b3, 0x5bb, 0x5aa, 0x5ad, 0x598, 0x597, 0x5a9, 0x593,
	0x5a5, 0x5b0, 0x5aa, 0x593, 0x597, 0x580, 0x580, 0x5a9,
	0x5bb, 0x5b8, 0x5b3, 0x5bf, 0x5bb, 0x5a9, 0x59d, 0x5a3,
]

CONTANI_FRAME_SIZES = [
	0x602, 0x5f7, 0x622, 0x613, 0x608, 0x601, 0x5ee, 0x5dc,
	0x5d5, 0x5dc, 0x5da, 0x5ec, 0x5f7, 0x5fd, 0x60c, 0x651,
	0x639, 0x62e, 0x61e, 0x630, 0x627, 0x629, 0x61b,
]

ANIM_BPK_TABLES = {
	"REPAANI.BPK": REPAANI_FRAME_SIZES,
	"CONTANI.BPK": CONTANI_FRAME_SIZES,
}

ANIM_FRAME_WIDTH = 96
ANIM_FRAME_HEIGHT = 64

# Per-frame ENCODED byte lengths for the MENU.BPA shop/garage car preview
# icons (spun on screen by bpk_frame96_decode_blit()). Each entry is really
# N independently LZW-encoded 96x64 frames concatenated back to back, same
# as REPAANI.BPK/CONTANI.BPK above -- but unlike those, the frame table
# isn't stored in the BPA at all. The game keeps it as compiled-in data
# (car_enc_table / engine_enc_table / tires_enc_table / armor_enc_table in
# car_data.c) and walks it with a running byte offset, so it has to be
# transcribed here too, or this class of asset can't be split into frames
# on extraction (and re-encoded as one combined stream on packing, which
# would leave every frame but the first as decode garbage -- the same bug
# this file has for the ENGINE.BPA car sprites, just for a different asset).
# Ported verbatim from car_data.c; comments there give the real car names.
CAR_ENC_TABLE = [
	[  # [0] KUPLA -- VAGABOND
		0x6a7, 0x6b5, 0x6d3, 0x6e1, 0x6de, 0x6ca, 0x6d6, 0x6b5,
		0x6c6, 0x6ad, 0x6aa, 0x6bb, 0x6ab, 0x6c0, 0x6a5, 0x6b6,
		0x6a2, 0x6ad, 0x6b1, 0x6c3, 0x6c3, 0x6d1, 0x6c1, 0x6b8,
		0x6bc, 0x6bb, 0x6bd, 0x6c3, 0x6b8, 0x6b0, 0x695, 0x668,
		0x694, 0x697, 0x6a7, 0x6c6, 0x6d5, 0x6c1, 0x6ad, 0x686,
		0x697, 0x681, 0x689, 0x68c, 0x676, 0x684, 0x69f, 0x69c,
		0x69e, 0x6d7, 0x6d2, 0x6f8, 0x702, 0x6ff, 0x701, 0x70d,
		0x70d, 0x6fe, 0x710, 0x6fe, 0x6e4, 0x6cc, 0x690, 0x689,
	],
	[  # [1] PICKUP -- DERVISH
		0x676, 0x694, 0x6c0, 0x71f, 0x73c, 0x759, 0x76d, 0x771,
		0x777, 0x744, 0x70d, 0x705, 0x709, 0x6ca, 0x681, 0x65c,
		0x65c, 0x676, 0x695, 0x68c, 0x6a2, 0x6b8, 0x6aa, 0x6ab,
		0x694, 0x67b, 0x66f, 0x659, 0x621, 0x5e3, 0x5a5, 0x53f,
		0x51a, 0x54d, 0x579, 0x5c4, 0x5ef, 0x616, 0x617, 0x63b,
		0x653, 0x665, 0x672, 0x65d, 0x670, 0x658, 0x65a, 0x64d,
		0x65a, 0x674, 0x688, 0x6c3, 0x710, 0x720, 0x734, 0x75d,
		0x7c4, 0x7b8, 0x7a8, 0x787, 0x765, 0x736, 0x6b5, 0x67b,
	],
	[  # [2] SEDAN -- SENTINEL
		0x611, 0x61e, 0x642, 0x690, 0x6ad, 0x6c3, 0x6bb, 0x6cb,
		0x6ab, 0x6b5, 0x693, 0x67b, 0x65d, 0x65a, 0x66b, 0x664,
		0x64d, 0x63f, 0x63f, 0x643, 0x648, 0x663, 0x664, 0x65c,
		0x651, 0x639, 0x61b, 0x5e5, 0x5e1, 0x5ce, 0x59a, 0x566,
		0x580, 0x5b4, 0x5ca, 0x5d8, 0x5e3, 0x5d6, 0x5c2, 0x5be,
		0x5e1, 0x5df, 0x5f2, 0x5f5, 0x5e4, 0x61a, 0x631, 0x621,
		0x63d, 0x660, 0x673, 0x66b, 0x66e, 0x6a2, 0x6b1, 0x6a6,
		0x69e, 0x68a, 0x6a7, 0x697, 0x6a0, 0x660, 0x632, 0x5f7,
	],
	[  # [3] CAMARO -- SHRIEKER
		0x660, 0x64a, 0x673, 0x697, 0x6d9, 0x715, 0x726, 0x710,
		0x701, 0x6d7, 0x6b6, 0x66f, 0x64d, 0x634, 0x63c, 0x629,
		0x62d, 0x637, 0x644, 0x63d, 0x642, 0x64f, 0x63b, 0x623,
		0x61e, 0x5fa, 0x5c9, 0x5a9, 0x598, 0x566, 0x530, 0x4f2,
		0x4ed, 0x505, 0x545, 0x55d, 0x59a, 0x5bb, 0x5d8, 0x5da,
		0x5f5, 0x610, 0x623, 0x630, 0x626, 0x616, 0x629, 0x629,
		0x62e, 0x62e, 0x658, 0x63f, 0x676, 0x690, 0x6d6, 0x6e9,
		0x705, 0x702, 0x715, 0x717, 0x6fa, 0x6c3, 0x67f, 0x670,
	],
	[  # [4] PORSCHE -- WRAITH
		0x6cc, 0x6e0, 0x70a, 0x731, 0x743, 0x747, 0x736, 0x71f,
		0x722, 0x6e7, 0x6d9, 0x679, 0x64a, 0x62d, 0x61e, 0x622,
		0x604, 0x608, 0x61b, 0x629, 0x647, 0x651, 0x660, 0x672,
		0x673, 0x673, 0x66f, 0x66b, 0x655, 0x623, 0x606, 0x604,
		0x622, 0x621, 0x62d, 0x652, 0x664, 0x659, 0x65e, 0x653,
		0x65d, 0x63b, 0x653, 0x63f, 0x63d, 0x63d, 0x627, 0x61a,
		0x60c, 0x616, 0x613, 0x63c, 0x658, 0x6a9, 0x6d1, 0x701,
		0x71b, 0x72a, 0x720, 0x71b, 0x709, 0x6f3, 0x6dc, 0x6c7,
	],
	[  # [5] LOTUS -- DELIVERATOR
		0x76b, 0x757, 0x76b, 0x76c, 0x77e, 0x777, 0x76b, 0x77a,
		0x74f, 0x756, 0x760, 0x72d, 0x73a, 0x722, 0x710, 0x708,
		0x703, 0x6fa, 0x6fa, 0x6ef, 0x6f8, 0x6d9, 0x6ce, 0x6c8,
		0x6a5, 0x6b1, 0x68a, 0x67e, 0x64e, 0x63d, 0x61e, 0x634,
		0x648, 0x627, 0x652, 0x63c, 0x64d, 0x64a, 0x65c, 0x679,
		0x69b, 0x6a5, 0x6c1, 0x6bd, 0x6aa, 0x6c7, 0x6e8, 0x701,
		0x702, 0x715, 0x710, 0x743, 0x74e, 0x77c, 0x770, 0x781,
		0x798, 0x7ba, 0x7ba, 0x7a4, 0x792, 0x75b, 0x761, 0x75d,
	],
]

ENGINE_ENC_TABLE = [
	[
		0x6b4, 0x6b1, 0x6bc, 0x6b2, 0x6a5, 0x6bf, 0x6a6, 0x6b2, 0x6b2, 0x6c8, 0x6cb, 0x6e0,
		0x6d9, 0x6ef, 0x6cc, 0x6c3, 0x6c1, 0x6d2, 0x6ce, 0x6de, 0x6d1, 0x6b2, 0x6b2, 0x6b6,
	],
	[
		0x75d, 0x76d, 0x76d, 0x771, 0x76d, 0x77b, 0x76c, 0x764, 0x74e, 0x73c, 0x731, 0x739,
		0x71b, 0x70a, 0x710, 0x709, 0x70c, 0x71b, 0x71e, 0x72a, 0x740, 0x756, 0x73f, 0x760,
	],
	[
		0x800, 0x7e8, 0x7c7, 0x7b5, 0x79f, 0x7a3, 0x768, 0x76b, 0x764, 0x752, 0x755, 0x74f,
		0x74c, 0x74a, 0x747, 0x752, 0x747, 0x747, 0x759, 0x762, 0x785, 0x7a3, 0x7bc, 0x7e4,
	],
	[
		0x93e, 0x92c, 0x92c, 0x923, 0x93b, 0x91e, 0x915, 0x902, 0x8fc, 0x8e9, 0x8e1, 0x8cb,
		0x8c5, 0x8c0, 0x8bd, 0x8d0, 0x8d6, 0x8cc, 0x8d8, 0x8e9, 0x908, 0x90a, 0x91e, 0x929,
	],
]

TIRES_ENC_TABLE = [
	[0x6c3, 0x6c1, 0x6c3, 0x6c1, 0x6c3, 0x6bd, 0x6bc, 0x6ce, 0x6bc, 0x6d2, 0x6c0, 0x6bc],
	[0x6e4, 0x6e9, 0x6e2, 0x6ed, 0x6e9, 0x6eb, 0x6ef, 0x6dd, 0x6d3, 0x6e1, 0x6e4, 0x6e4],
	[0x72e, 0x750, 0x734, 0x74f, 0x73c, 0x747, 0x74b, 0x745, 0x738, 0x741, 0x74c, 0x74b],
	[0x7df, 0x7df, 0x7f1, 0x7f7, 0x7e9, 0x7f3, 0x7ea, 0x7ec, 0x7f3, 0x802, 0x7f0, 0x7e1],
]

ARMOR_ENC_TABLE = [
	[
		0x64e, 0x637, 0x629, 0x62e, 0x61c, 0x60f, 0x604, 0x5e0,
		0x5ef, 0x5f2, 0x5e4, 0x5ee, 0x5e0, 0x5e3, 0x5cf, 0x5cb,
	],
	[
		0x705, 0x713, 0x718, 0x705, 0x701, 0x6ec, 0x6ec, 0x6ec,
		0x6f3, 0x6f8, 0x6d3, 0x6ce, 0x6d3, 0x6ad, 0x681, 0x652,
	],
	[
		0x77e, 0x7ad, 0x7c4, 0x7c7, 0x7ce, 0x7e1, 0x7cb, 0x7c8,
		0x7c3, 0x7c8, 0x7a4, 0x786, 0x75b, 0x747, 0x6e7, 0x6ec,
	],
	[
		0x7d2, 0x7cf, 0x7e9, 0x7d9, 0x7d9, 0x7d0, 0x799, 0x787,
		0x75b, 0x782, 0x768, 0x74a, 0x717, 0x72f, 0x715, 0x6eb,
	],
]

ARCHIVE_ANIM_BPK_TABLES = {
	"MENU.BPA": {
		"KUPLA.BPK": CAR_ENC_TABLE[0],
		"PICKUP.BPK": CAR_ENC_TABLE[1],
		"SEDAN.BPK": CAR_ENC_TABLE[2],
		"CAMARO.BPK": CAR_ENC_TABLE[3],
		"PORSCHE.BPK": CAR_ENC_TABLE[4],
		"LOTUS.BPK": CAR_ENC_TABLE[5],
		"ENGI1.BPK": ENGINE_ENC_TABLE[0],
		"ENGI2.BPK": ENGINE_ENC_TABLE[1],
		"ENGI3.BPK": ENGINE_ENC_TABLE[2],
		"ENGI4.BPK": ENGINE_ENC_TABLE[3],
		"TIRE1.BPK": TIRES_ENC_TABLE[0],
		"TIRE2.BPK": TIRES_ENC_TABLE[1],
		"TIRE3.BPK": TIRES_ENC_TABLE[2],
		"TIRE4.BPK": TIRES_ENC_TABLE[3],
		"ARMOR1.BPK": ARMOR_ENC_TABLE[0],
		"ARMOR2.BPK": ARMOR_ENC_TABLE[1],
		"ARMOR3.BPK": ARMOR_ENC_TABLE[2],
		"ARMOR4.BPK": ARMOR_ENC_TABLE[3],
	},
}


def resolve_anim_frame_sizes(archive_name, bpk_name):
	archive_specific = ARCHIVE_ANIM_BPK_TABLES.get(archive_name.upper())
	if archive_specific and bpk_name in archive_specific:
		return archive_specific[bpk_name]

	return ANIM_BPK_TABLES.get(bpk_name)

TRACK_VISUAL_SUFFIX_KIND = {
	"-IMA.BPK": "full",
	"-MAS.BPK": "full",
	"-VAI.BPK": "quarter",
	"-LR1.BPK": "quarter",
}

TRACK_STRUCTURED_SUFFIXES = {
	"-SHA.BPK",
	"-SCE.BPK",
}
	

def rotate_byte(b, n):
	return ((b>>(n&7))|(b<<(8-(n&7))))&0xff


def decrypt_cmf(data):
	"""
	Decrypt MUSICS.BPA CMF payloads using dREncryption_decodeCMF logic.
	"""
	decoded = bytearray(data)
	for idx in range(len(decoded)):
		rotate = idx % 7
		if rotate:
			decoded[idx] = ((decoded[idx] << rotate) | (decoded[idx] >> (8 - rotate))) & 0xff
		decoded[idx] = (decoded[idx] + 0xef * idx + 0x93) & 0xff
	return bytes(decoded)


def detect_module_extension(decoded):
	if len(decoded) >= 0x30 and decoded[0x2c:0x30] == b"SCRM":
		return ".S3M"

	if len(decoded) >= 0x3c:
		if decoded[:0x11] == b"Extended Module: " and decoded[0x25] == 0x1a:
			version = int.from_bytes(decoded[0x3a:0x3c], "little")
			if version >= 0x0104:
				return ".XM"

	return None


def export_music_entry(output_dir, entry_name, encoded_data):
	decoded = decrypt_cmf(encoded_data)
	base_name = pathlib.Path(entry_name).stem
	ext = detect_module_extension(decoded)

	if ext is None:
		out_name = f"{base_name}.CMF.dec"
		with open(output_dir / out_name, "wb") as fout:
			fout.write(decoded)
		return out_name, "unknown"

	out_name = f"{base_name}{ext}"
	with open(output_dir / out_name, "wb") as fout:
		fout.write(decoded)
	return out_name, ext[1:]


def encrypt_cmf(decoded_data):
	"""
	Inverse of dREncryption_decodeCMF for writing MUSICS.BPA entries.
	"""
	encoded = bytearray(decoded_data)
	for idx in range(len(encoded)):
		encoded[idx] = (encoded[idx] - (0xef * idx + 0x93)) & 0xff
		rotate = idx % 7
		if rotate:
			encoded[idx] = rotate_byte(encoded[idx], rotate)
	return bytes(encoded)


def write_json(output_path, payload):
	with open(output_path, "w", encoding = "utf-8") as fout:
		json.dump(payload, fout, indent = 2)


def write_binary_fallback(output_dir, entry_name, entry_data):
	out_name = f"{entry_name}.bin"
	with open(output_dir / out_name, "wb") as fout:
		fout.write(entry_data)
	return out_name


def export_palette_entry(output_dir, entry_name, pal_data):
	out_name = f"{entry_name}.pal.json"
	write_json(output_dir / out_name, {
		"entry": entry_name,
		"size": len(pal_data),
		"bytes": list(pal_data),
	})
	return out_name


def load_palette_entry(path):
	with open(path, "r", encoding = "utf-8") as fin:
		payload = json.load(fin)
	values = payload.get("bytes", [])
	return bytes(int(v) & 0xff for v in values)


def load_manifest(directory):
	manifest_path = pathlib.Path(directory) / "__manifest__.json"
	if not manifest_path.exists():
		return None

	with open(manifest_path, "r", encoding = "utf-8") as fin:
		return json.load(fin)


def raw_palette_from_image(img):
	palette = img.getpalette()
	if palette is None:
		raise ValueError("Indexed PNG palette is missing")

	palette = palette[:256*3]
	if all((value % 4) == 0 for value in palette):
		return bytes((value // 4) & 0xff for value in palette)

	return bytes(value & 0xff for value in palette)


def encode_png_entry(path):
	img = Image.open(path)
	if img.mode != "P":
		img = img.convert("P")
	return encode_bpk(img.tobytes())


def encode_track_visual_from_png(path):
	img = Image.open(path)
	if img.mode != "P":
		img = img.convert("P")

	decoded = b"\x00" * 0x0a + raw_palette_from_image(img) + img.tobytes()
	return encode_bpk(decoded)


def export_png_animation(output_dir, bpk_name, frames):
	for frame_idx, frame in enumerate(frames):
		frame_name = f"{bpk_name}.frame{frame_idx:03d}.png"
		frame.save(output_dir / frame_name)


def encode_animation_from_png(output_dir, bpk_name, combined = False):
	"""
	Re-encode a BPK animation from its extracted per-frame PNGs.

	Two genuinely different on-disk formats share the "N numbered PNG
	frames" extraction layout, and must be re-packed differently:

	  - [combined] entries (see ARCHIVE_FRAME_LAYOUTS, e.g. the 96-frame
	    car rotation strips KUPLA.BPK/CAMARO.BPK/...) are ONE continuous
	    LZW stream for the whole sprite sheet: the game decodes them with
	    a single decode call and only stops at the encoded stream's own
	    end. Extraction mirrors this -- one decode_bpk() call over the
	    whole entry, then sliced into per-frame PNGs afterwards -- so
	    packing must invert it the same way: concatenate all frames'
	    pixels first, then call encode_bpk() exactly once.
	  - Other multi-frame entries (see ANIM_BPK_TABLES, e.g. REPAANI.BPK/
	    CONTANI.BPK) really are N independently LZW-encoded streams
	    concatenated back to back (that's the only reason a per-frame
	    ENCODED byte-length table is needed to extract them at all), so
	    each frame must keep getting its own encode_bpk() call.

	Encoding every frame separately for a [combined] entry embeds an
	end-of-stream marker after frame 0 alone -- the game's single
	continuous decode stops right there, so only the first frame ever
	makes it into the destination buffer and every other rotation is
	left as whatever was already in memory.
	"""
	frame_files = [
		path.name
		for path in sorted(output_dir.glob(f"{bpk_name}.frame*.png"))
		if re.match(rf"^{re.escape(bpk_name)}\.frame\d+\.png$", path.name)
	]

	if not frame_files:
		raise ValueError(f"No animation frame files found for {bpk_name}")

	frame_bytes = []
	for frame_name in frame_files:
		frame_path = output_dir / frame_name
		if not frame_path.exists():
			raise FileNotFoundError(f"Missing animation frame: {frame_path}")

		img = Image.open(frame_path)
		if img.mode != "P":
			img = img.convert("P")
		frame_bytes.append(img.tobytes())

	if combined:
		return encode_bpk(b"".join(frame_bytes))

	return b"".join(encode_bpk(chunk) for chunk in frame_bytes)


def is_combined_frame_animation(archive_name, bpk_name):
	return resolve_frame_layout(archive_name, bpk_name) is not None


def read_norepack_anim_fallback(directory, entry):
	"""
	See the "bpk_anim_png_norepack" note in extract(): this entry is N
	independently-encoded frames located by a per-frame encoded-byte-length
	table baked into the game's .exe (not the BPA), so encode_bpk() cannot
	rebuild it from the extracted PNGs without desyncing that table for
	every frame after the first. Edits to the .frameNNN.png files for this
	entry are intentionally ignored; the pristine encoded bytes are kept.
	"""
	entry_name = entry["name"]
	fallback_name = entry.get("fallback")
	fallback_path = directory / fallback_name if fallback_name else None

	if fallback_path is None or not fallback_path.exists():
		raise FileNotFoundError(
			f"{entry_name}: repacking this animation from PNG frames isn't supported (see "
			f"bpk_anim_png_norepack in bpa.py), and its pristine-bytes fallback is missing -- "
			f"re-extract the archive, or pack with --file pointing at an original copy of it."
		)

	print(f"note: {entry_name} frame edits ignored -- repacking this animation isn't supported, keeping original bytes")
	return fallback_path.read_bytes()


def read_manifest_entry_bytes(directory, entry, archive_name = ""):
	"""
	Returns (data, kind), where kind is one of "palette", "music", "image",
	"norepack" (animation frame edits ignored, pristine bytes kept) or
	"binary" -- used by pack() to report an accurate replacement summary
	instead of always claiming nothing happened in manifest mode.
	"""
	entry_name = entry["name"]
	entry_type = entry.get("type")
	base_name = pathlib.Path(entry_name).stem
	entry_upper = entry_name.upper()

	if entry_upper.endswith(".PAL"):
		pal_json = directory / f"{entry_name}.pal.json"
		if pal_json.exists():
			return load_palette_entry(pal_json), "palette"

	if entry_upper.endswith(".CMF"):
		for ext in (".S3M", ".XM", ".CMF.dec"):
			replacement = directory / f"{base_name}{ext}"
			if replacement.exists():
				return encrypt_cmf(replacement.read_bytes()), "music"

	if entry_upper.endswith(".BPK"):
		if entry_type == "bpk_anim_png_norepack":
			return read_norepack_anim_fallback(directory, entry), "norepack"

		anim_frames = [p for p in sorted(directory.glob(f"{entry_name}.frame*.png")) if re.match(rf"^{re.escape(entry_name)}\.frame\d+\.png$", p.name)]
		if anim_frames:
			if Image is None:
				raise RuntimeError(f"Pillow missing, cannot repack {entry_name} from PNG")
			combined = is_combined_frame_animation(archive_name, entry_upper)
			return encode_animation_from_png(directory, entry_name, combined), "image"

		png = directory / f"{entry_name}.png"
		if png.exists():
			if Image is None:
				raise RuntimeError(f"Pillow missing, cannot repack {entry_name} from PNG")
			if entry_type == "track_visual_png":
				return encode_track_visual_from_png(png), "image"
			return encode_png_entry(png), "image"

	direct_file = directory / entry_name
	if direct_file.exists():
		return direct_file.read_bytes(), "binary"

	fallback_name = entry.get("fallback")
	if fallback_name:
		fallback_path = directory / fallback_name
		if fallback_path.exists():
			return fallback_path.read_bytes(), "binary"

	fallback_bin = directory / f"{entry_name}.bin"
	if fallback_bin.exists():
		return fallback_bin.read_bytes(), "binary"

	raise FileNotFoundError(f"No extracted data found for {entry_name}")


def is_track_archive(archive_name, bpa):
	if not re.match(r"^TR\d+\.BPA$", archive_name):
		return False

	return any(entry_name.upper().endswith("-INF.BIN") for entry_name in bpa.keys())


def parse_track_inf(track_inf_data):
	if len(track_inf_data) < 508:
		return None

	def dword_at(offset):
		return int.from_bytes(track_inf_data[offset:offset+4], "little")

	track_info = {
		"width": dword_at(0),
		"height": dword_at(4),
		"lap_cells": dword_at(8),
		"startups": [],
		"powerups": [],
		"spectators": [],
	}

	offset = 12
	for _ in range(4):
		track_info["startups"].append({
			"x": dword_at(offset),
			"y": dword_at(offset+4),
			"rot": dword_at(offset+8),
		})
		offset += 12

	for _ in range(16):
		track_info["powerups"].append({
			"x": dword_at(offset),
			"y": dword_at(offset+4),
		})
		offset += 8

	for _ in range(20):
		track_info["spectators"].append({
			"x": dword_at(offset),
			"y": dword_at(offset+4),
			"type": dword_at(offset+8),
			"rot": dword_at(offset+12),
		})
		offset += 16

	return track_info


def get_track_bpk_suffix_kind(bpk_name):
	bpk_upper = bpk_name.upper()
	for suffix, kind in TRACK_VISUAL_SUFFIX_KIND.items():
		if bpk_upper.endswith(suffix):
			return kind

	for suffix in TRACK_STRUCTURED_SUFFIXES:
		if bpk_upper.endswith(suffix):
			return suffix

	return None


def extract_track_embedded_palette(decoded):
	if len(decoded) < 0x30a:
		return None

	return decode_pal(decoded[0x0a:0x30a])


def export_track_non_bpk_entry(output_dir, entry_name, entry_data):
	out_path = output_dir / entry_name
	with open(out_path, "wb") as fout:
		fout.write(entry_data)

	entry_upper = entry_name.upper()
	if entry_upper.endswith("-INF.BIN"):
		info = parse_track_inf(entry_data)
		if info is not None:
			write_json(output_dir / f"{entry_name}.json", info)
			return "track metadata"

	if entry_upper.endswith("-DRV.DAT") and len(entry_data) >= 0x200 * 4:
		drv_vals = struct.unpack("<512f", entry_data[:0x200*4])
		write_json(output_dir / f"{entry_name}.json", {"count": 512, "values": list(drv_vals)})
		return "physics float table"

	if entry_upper.endswith("-OHI.DAT") and len(entry_data) >= 0x100 * 4:
		ohi_vals = struct.unpack("<256i", entry_data[:0x100*4])
		write_json(output_dir / f"{entry_name}.json", {"count": 256, "values": list(ohi_vals)})
		return "height int table"

	if entry_upper.endswith(".TAB") and len(entry_data) >= 0x100:
		write_json(output_dir / f"{entry_name}.json", {"count": 256, "values": list(entry_data[:0x100])})
		return "lookup table"

	return "raw data"


def parse_track_sha_header(decoded):
	if len(decoded) < 8:
		return None

	object_count = int.from_bytes(decoded[0:4], "little")
	shadow_count = int.from_bytes(decoded[4:8], "little")
	return {
		"num_track_objects": object_count,
		"num_shadows": shadow_count,
		"decoded_size": len(decoded),
	}


def parse_track_sce_header(decoded):
	if len(decoded) < 2:
		return None

	object_count = decoded[0]
	texture_count_offset = 1 + object_count * 0xc50
	texture_count = decoded[texture_count_offset] if texture_count_offset < len(decoded) else None
	return {
		"num_objects": object_count,
		"num_textures": texture_count,
		"texture_count_offset": texture_count_offset,
		"decoded_size": len(decoded),
	}


def export_track_visual_bpk(output_dir, bpk_name, decoded, track_info, palette, report):
	kind = get_track_bpk_suffix_kind(bpk_name)
	if kind not in ("full", "quarter"):
		return False

	if Image is None:
		print(f"note: Pillow missing, cannot export image for {bpk_name}")
		report["image_skipped"] += 1
		return False

	if track_info is None:
		print(f"warning: cannot render {bpk_name} without parsed track dimensions")
		return False

	track_w = track_info["width"]
	track_h = track_info["height"]
	if kind == "quarter":
		track_w >>= 2
		track_h >>= 2

	if track_w <= 0 or track_h <= 0:
		print(f"warning: invalid dimensions for {bpk_name}")
		return False

	pixel_offset = 0x30a
	pixel_size = track_w * track_h
	if len(decoded) < pixel_offset + pixel_size:
		print(f"warning: {bpk_name} decoded payload is smaller than expected ({pixel_size} bytes)")
		return False

	pixels = decoded[pixel_offset:pixel_offset+pixel_size]
	img = as_paletted_image(pixels, track_w, track_h, palette)
	img.save(output_dir / f"{bpk_name}.png")
	report["png_count"] += 1
	report["track_visual_count"] += 1

	# Only -IMA.BPK's embedded VGA palette (raw 0x300 bytes at offset 0xa,
	# untouched -- NOT the same as the `palette` list decode_pal() already
	# produced above for coloring this PNG) is actually read by the C
	# engine (race_assets_load.c loads it into track_palette); -MAS.BPK is
	# "full" kind too but its embedded palette is never consumed, so this
	# stays specific to -IMA.BPK rather than every "full"/"quarter" visual.
	if bpk_name.upper().endswith("-IMA.BPK"):
		with open(output_dir / f"{bpk_name}.rawpal", "wb") as fout:
			fout.write(decoded[0x0a:0x30a])

	print(f"track image: {bpk_name}.png ({track_w}x{track_h}) with embedded palette")
	return True
	
	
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
	"""
	Decode a PAL payload into a 768-byte RGB palette for PIL.
	The game palettes are usually VGA 6-bit channels (0..63), so scale to 8-bit.
	"""
	if len(data) < 3:
		return [0] * (256*3)

	palette_bytes = data[:256*3]
	if len(palette_bytes) % 3 != 0:
		palette_bytes = palette_bytes[:len(palette_bytes) - (len(palette_bytes) % 3)]

	max_channel = max(palette_bytes) if palette_bytes else 0
	scale = 4 if max_channel <= 0x3f else 1

	pal = []
	for i in range(0, len(palette_bytes), 3):
		r = min(255, palette_bytes[i] * scale)
		g = min(255, palette_bytes[i+1] * scale)
		b = min(255, palette_bytes[i+2] * scale)
		pal.extend([r, g, b])

	while len(pal) < 256*3:
		pal.extend([0, 0, 0])

	return pal[:256*3]


def choose_palette_for_bpk(archive_name, bpk_name, palettes, palette_override = None, fallback_palette = None):
	if not palettes:
		if fallback_palette is not None:
			return "(external fallback)", fallback_palette
		return None, None

	if palette_override:
		override_name = palette_override.upper()
		if override_name in palettes:
			return override_name, palettes[override_name]

	bpk_upper = bpk_name.upper()
	if bpk_upper.endswith(".BPK"):
		same_stem = bpk_upper[:-4] + ".PAL"
		if same_stem in palettes:
			return same_stem, palettes[same_stem]

	if archive_name.upper() == "MENU.BPA" and "MENU.PAL" in palettes:
		return "MENU.PAL", palettes["MENU.PAL"]

	first_name = sorted(palettes.keys())[0]
	return first_name, palettes[first_name]


def as_paletted_image(decoded, width, height, palette):
	if Image is None:
		raise RuntimeError("Pillow is required for image export")

	expected_size = width * height
	if len(decoded) < expected_size:
		decoded = decoded + bytes(expected_size - len(decoded))
	elif len(decoded) > expected_size:
		decoded = decoded[:expected_size]

	img = Image.frombytes("P", (width, height), decoded)
	img.putpalette(palette)
	return img


def resolve_width(archive_name, bpk_name):
	archive_overrides = ARCHIVE_WIDTH_OVERRIDES.get(archive_name.upper())
	if archive_overrides and bpk_name in archive_overrides:
		return archive_overrides[bpk_name]

	return IMG_WIDTHS.get(bpk_name)


def resolve_frame_layout(archive_name, bpk_name):
	return ARCHIVE_FRAME_LAYOUTS.get(archive_name.upper(), {}).get(bpk_name)


def should_skip_visual_export(archive_name, bpk_name):
	non_visual = ARCHIVE_NON_VISUAL_BPK.get(archive_name.upper())
	return non_visual is not None and bpk_name in non_visual


def export_animation_from_decoded(output_dir, bpk_name, decoded, palette, frame_width, frame_height, frame_count, frame_ms):
	frame_size = frame_width * frame_height
	needed = frame_size * frame_count
	if len(decoded) < needed:
		print(f"warning: {bpk_name} decoded bytes shorter than expected animation layout")
		return False

	frames = []
	for frame_idx in range(frame_count):
		start = frame_idx * frame_size
		chunk = decoded[start:start + frame_size]
		frames.append(as_paletted_image(chunk, frame_width, frame_height, palette))

	if not frames:
		return False

	export_png_animation(output_dir, bpk_name, frames)
	return True


def export_animation(output_dir, bpk_name, encoded_data, frame_sizes, palette, frame_ms):
	frames = []
	offset = 0

	for frame_size in frame_sizes:
		decoded = decode_bpk(encoded_data[offset:])
		frames.append(as_paletted_image(decoded, ANIM_FRAME_WIDTH, ANIM_FRAME_HEIGHT, palette))
		offset += frame_size

	if not frames:
		return False

	export_png_animation(output_dir, bpk_name, frames)

	return True


def extract(filename, all_palettes = False, animate = True, frame_ms = 66, palette_override = None, guess_widths = False, fallback_palette = None):
	output_dir = pathlib.Path(filename.name + "_dir")
	output_dir.mkdir(exist_ok = True)

	bpa = read_bpa_file(filename)
	print(bpa.keys())

	palettes = {}
	archive_name = filename.name.upper()
	track_archive = is_track_archive(archive_name, bpa)
	track_info = None
	manifest = {
		"schema_version": 1,
		"archive": filename.name,
		"entries": [],
	}
	manifest_seen = set()

	def add_manifest(entry_name, entry_type, outputs, fallback = None):
		manifest_seen.add(entry_name)
		item = {
			"name": entry_name,
			"type": entry_type,
		}
		if outputs:
			item["outputs"] = outputs
		if fallback:
			item["fallback"] = fallback
		manifest["entries"].append(item)

	report = {
		"pal_count": 0,
		"bpk_count": 0,
		"png_count": 0,
		"anim_count": 0,
		"skipped_anim": 0,
		"skipped_non_visual": 0,
		"unknown_width": 0,
		"music_count": 0,
		"music_unknown": 0,
		"track_raw_count": 0,
		"track_palette_count": 0,
		"track_visual_count": 0,
		"image_skipped": 0,
	}

	if track_archive:
		for name, data in bpa.items():
			if name.upper().endswith("-INF.BIN"):
				track_info = parse_track_inf(data)
				break

	for name, data in bpa.items():
		if track_archive and not name.upper().endswith(".BPK"):
			kind = export_track_non_bpk_entry(output_dir, name, data)
			report["track_raw_count"] += 1
			outputs = [name]
			json_sidecar = f"{name}.json"
			if (output_dir / json_sidecar).exists():
				outputs.append(json_sidecar)
			add_manifest(name, "track_raw", outputs)
			print(f"track data: {name} ({kind})")
			continue

		if name.upper().endswith(".PAL"):
			palette_name = name.upper()
			palettes[palette_name] = decode_pal(data)
			pal_json = export_palette_entry(output_dir, name, data)
			add_manifest(name, "palette_json", [pal_json])
			report["pal_count"] += 1

	if palette_override and palette_override.upper() not in palettes:
		print(f"warning: palette override '{palette_override}' not found, using auto-map")

	for name, data in bpa.items():
		if track_archive and not name.upper().endswith(".BPK"):
			continue

		if archive_name == "MUSICS.BPA":
			if name.upper().endswith(".CMF"):
				out_name, module_type = export_music_entry(output_dir, name, data)
				add_manifest(name, "music_decoded", [out_name])
				report["music_count"] += 1
				if module_type == "unknown":
					report["music_unknown"] += 1
				print(f"music: {name} -> {out_name} ({module_type})")
			continue

		if name.upper().endswith(".BPK"):
			report["bpk_count"] += 1
			bpk_name = name.upper()

			if track_archive:
				decoded = decode_bpk(data)

				kind = get_track_bpk_suffix_kind(bpk_name)
				if kind == "-SHA.BPK":
					with open(output_dir / f"{name}.data", "wb") as fout:
						fout.write(decoded)
					sha_info = parse_track_sha_header(decoded)
					if sha_info is not None:
						write_json(output_dir / f"{name}.json", sha_info)
					fallback_name = write_binary_fallback(output_dir, name, data)
					add_manifest(name, "track_sha", [f"{name}.data", f"{name}.json"], fallback_name)
					print(f"track data: {name} (shadow/object metadata)")
					continue

				if kind == "-SCE.BPK":
					with open(output_dir / f"{name}.data", "wb") as fout:
						fout.write(decoded)
					sce_info = parse_track_sce_header(decoded)
					if sce_info is not None:
						write_json(output_dir / f"{name}.json", sce_info)
					fallback_name = write_binary_fallback(output_dir, name, data)
					add_manifest(name, "track_sce", [f"{name}.data", f"{name}.json"], fallback_name)
					print(f"track data: {name} (scene metadata)")
					continue

				if kind in ("full", "quarter"):
					embedded_palette = extract_track_embedded_palette(decoded)
					if embedded_palette is None:
						print(f"warning: {name} missing embedded palette payload")
						with open(output_dir / f"{name}.data", "wb") as fout:
							fout.write(decoded)
						fallback_name = write_binary_fallback(output_dir, name, data)
						add_manifest(name, "track_visual_missing_palette", [f"{name}.data"], fallback_name)
						continue

					report["track_palette_count"] += 1
					if export_track_visual_bpk(output_dir, name, decoded, track_info, embedded_palette, report):
						add_manifest(name, "track_visual_png", [])
					else:
						with open(output_dir / f"{name}.data", "wb") as fout:
							fout.write(decoded)
						fallback_name = write_binary_fallback(output_dir, name, data)
						add_manifest(name, "track_visual_unrendered", [f"{name}.data"], fallback_name)
					continue

				with open(output_dir / f"{name}.data", "wb") as fout:
					fout.write(decoded)
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "track_bpk_raw", [f"{name}.data"], fallback_name)
				print(f"track data: {name} (raw BPK payload exported)")
				continue

			selected_pal_name, selected_palette = choose_palette_for_bpk(archive_name, bpk_name, palettes, palette_override, fallback_palette)
			if selected_palette is None:
				print(f"warning: no palette available for {name}, skipping PNG export")
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "bpk_no_palette", [], fallback_name)
				continue

			if Image is None:
				print(f"note: Pillow missing, cannot export image for {name}")
				report["image_skipped"] += 1
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "bpk_no_pillow", [], fallback_name)
				continue

			anim_frame_sizes = resolve_anim_frame_sizes(archive_name, bpk_name)
			if animate and anim_frame_sizes is not None:
				if export_animation(output_dir, name, data, anim_frame_sizes, selected_palette, frame_ms):
					report["png_count"] += 1
					report["anim_count"] += 1
					# This entry is N independently-encoded frames, and the
					# game finds each one via a per-frame encoded-byte-length
					# table compiled into the .exe (not stored in the BPA),
					# so pack() cannot safely rebuild it from edited PNGs --
					# encode_bpk() doesn't reproduce the original per-frame
					# byte lengths, which would desync those fixed offsets
					# for every frame after the first. Always keep a pristine
					# fallback so pack() can leave this entry untouched.
					fallback_name = write_binary_fallback(output_dir, name, data)
					add_manifest(name, "bpk_anim_png_norepack", [], fallback_name)
					print(f"animated: {name}.frameNNN.png with {selected_pal_name} (view/export only -- repack not supported, see note in bpa.py)")
				else:
					report["skipped_anim"] += 1
					fallback_name = write_binary_fallback(output_dir, name, data)
					add_manifest(name, "bpk_anim_failed", [], fallback_name)
				continue

			if bpk_name == "FRAMES.BPK":
				report["skipped_anim"] += 1
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "bpk_frames_unsupported", [], fallback_name)
				print("note: FRAMES.BPK uses cinematic metadata and is skipped for now")
				continue

			if should_skip_visual_export(archive_name, bpk_name):
				report["skipped_non_visual"] += 1
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "bpk_non_visual", [], fallback_name)
				print(f"note: {name} is treated as non-visual data and skipped")
				continue

			decoded = decode_bpk(data)

			frame_layout = resolve_frame_layout(archive_name, bpk_name)
			if animate and frame_layout:
				frame_width, frame_height, frame_count = frame_layout
				if export_animation_from_decoded(output_dir, name, decoded, selected_palette, frame_width, frame_height, frame_count, frame_ms):
					report["png_count"] += 1
					report["anim_count"] += 1
					add_manifest(name, "bpk_anim_png", [])
					print(f"animated: {name}.frameNNN.png with {selected_pal_name} ({frame_count} frames)")
					continue
				
			width = resolve_width(archive_name, bpk_name)
			if width:
				height = len(decoded)//width
				if len(decoded) % width != 0:
					print(f"warning: {name} seems to be broken")

				if height > 0:
					base_img = as_paletted_image(decoded, width, height, selected_palette)
					base_img.save(output_dir / f"{name}.png")
					report["png_count"] += 1
					add_manifest(name, "bpk_png", [])
					print(f"image: {name}.png with {selected_pal_name}")

					if all_palettes:
						for pal_name, pal_vals in palettes.items():
							if pal_name == selected_pal_name:
								continue
							variant = as_paletted_image(decoded, width, height, pal_vals)
							variant.save(output_dir / f"{name}.{pal_name}.png")
				else:
					with open(output_dir / f"{name}.data", "wb") as fout:
						fout.write(decoded)
					fallback_name = write_binary_fallback(output_dir, name, data)
					add_manifest(name, "bpk_empty_height", [f"{name}.data"], fallback_name)
			else:
				report["unknown_width"] += 1
				print(f"warning: no known width for {name}")
				with open(output_dir / f"{name}.data", "wb") as fout:
					fout.write(decoded)
				fallback_name = write_binary_fallback(output_dir, name, data)
				add_manifest(name, "bpk_unknown_width", [f"{name}.data"], fallback_name)
				if guess_widths:
					for val in range(2, 640):
						if len(decoded) % val == 0:
							try:
								img = Image.frombytes("L", (val, len(decoded)//val), decoded)
								img.save(output_dir / f"{name}{val}.png")
							except Exception as e:
								print(e)
								pass
				else:
					print("note: use --guess-widths to generate heuristic width variants")

	for entry_name, entry_data in bpa.items():
		if entry_name in manifest_seen:
			continue

		fallback_name = write_binary_fallback(output_dir, entry_name, entry_data)
		add_manifest(entry_name, "fallback_only", [], fallback_name)

	write_json(output_dir / "__manifest__.json", manifest)

	print(f"extraction report: {report}")
	

def pack(filename, directory):
	bpa = None
	manifest = load_manifest(directory)
	output_name = None

	image_replaced = 0
	music_replaced = 0
	palette_replaced = 0
	binary_replaced = 0
	norepack_kept = 0

	if filename is not None:
		bpa = read_bpa_file(filename)
		print(bpa.keys())
		output_name = filename.name
	elif manifest is not None:
		manifest_archive_name = (manifest.get("archive") or "").upper()
		bpa = {}
		for entry in manifest.get("entries", []):
			data, kind = read_manifest_entry_bytes(directory, entry, manifest_archive_name)
			bpa[entry["name"]] = data
			if kind == "palette":
				palette_replaced += 1
			elif kind == "music":
				music_replaced += 1
			elif kind == "image":
				image_replaced += 1
			elif kind == "norepack":
				norepack_kept += 1
			else:
				binary_replaced += 1
		print(bpa.keys())
		output_name = manifest.get("archive") or pathlib.Path(directory).name.removesuffix("_dir")
	else:
		raise FileNotFoundError("Cannot pack without --file unless __manifest__.json exists in the extracted directory")

	for name in list(bpa.keys()):
		if filename is None and manifest is not None:
			break

		replaced = False

		if name.upper().endswith(".PAL"):
			pal_json = directory / f"{name}.pal.json"
			if pal_json.exists():
				bpa[name] = load_palette_entry(pal_json)
				palette_replaced += 1
				replaced = True

		if name.upper().endswith(".CMF"):
			base_name = pathlib.Path(name).stem
			for ext in (".S3M", ".XM", ".CMF.dec"):
				replacement = directory / f"{base_name}{ext}"
				if replacement.exists():
					decoded = replacement.read_bytes()
					bpa[name] = encrypt_cmf(decoded)
					music_replaced += 1
					replaced = True
					break

		if name.upper().endswith(".BPK"):
			anim_frames = [p for p in sorted(directory.glob(f"{name}.frame*.png")) if re.match(rf"^{re.escape(name)}\.frame\d+\.png$", p.name)]
			png = directory / f"{name}.png"
			if anim_frames or png.exists():
				if Image is None:
					print(f"warning: Pillow missing, cannot repack {name} from PNG")
					continue
				if anim_frames:
					combined = is_combined_frame_animation(filename.name.upper(), name.upper())
					if combined:
						bpa[name] = encode_animation_from_png(directory, name, combined)
					else:
						# See read_norepack_anim_fallback()/the "bpk_anim_png_norepack"
						# note in extract(): this entry's frames are located by a
						# per-frame byte-length table baked into the .exe, which
						# encode_bpk() can't reproduce -- repacking it from PNG
						# would desync that table in-game. bpa[name] already holds
						# the original archive's pristine bytes for this entry, so
						# just leave it alone instead of corrupting it.
						print(f"note: {name} frame edits ignored -- repacking this animation isn't supported, keeping original bytes")
						norepack_kept += 1
						continue
				else:
					# Track visual BPKs (-IMA/-MAS/-VAI/-LR1) are decoded with a
					# 10-byte header + embedded 768-byte palette in front of the
					# actual pixel data (see extract_track_embedded_palette()/
					# export_track_visual_bpk()); encode_png_entry() alone would
					# write bare pixels with no header, shifting every pixel the
					# game reads by 0x30a bytes. Match manifest-mode packing
					# (which already checks entry_type == "track_visual_png")
					# by using the BPK name's own suffix as the same signal here,
					# where there's no manifest entry type to consult.
					if get_track_bpk_suffix_kind(name.upper()) in ("full", "quarter"):
						bpa[name] = encode_track_visual_from_png(png)
					else:
						bpa[name] = encode_png_entry(png)
				image_replaced += 1
				replaced = True

		if not replaced:
			direct_file = directory / name
			if direct_file.exists():
				bpa[name] = direct_file.read_bytes()
				binary_replaced += 1
				replaced = True

		if not replaced:
			fallback_bin = directory / f"{name}.bin"
			if fallback_bin.exists():
				bpa[name] = fallback_bin.read_bytes()
				binary_replaced += 1
				replaced = True
	
	write_bpa_file(f"{output_name}.new", bpa)
	print(f"pack summary: music replaced={music_replaced}, image replaced={image_replaced}, palette replaced={palette_replaced}, binary replaced={binary_replaced}, animations kept pristine (repack unsupported)={norepack_kept}")


def infer_pack_archive(file_arg, dir_arg):
	if file_arg:
		candidate = pathlib.Path(file_arg)
		if candidate.exists():
			return candidate
		return None

	if dir_arg:
		if load_manifest(dir_arg) is not None:
			return None

		dir_name = pathlib.Path(dir_arg).name
		if dir_name.lower().endswith("_dir"):
			archive_name = dir_name[:-4]
			for candidate in (pathlib.Path(archive_name), pathlib.Path("..") / archive_name):
				if candidate.exists():
					return candidate

	raise FileNotFoundError("BPA archive not found. Use --file, run pack next to <ARCHIVE>.BPA_dir, or provide an extracted dir with __manifest__.json")


SCALE_EXCLUDED_BPK_NAMES = {
	# POSNUM2.BPK is a dead asset -- decoded into track_vehicle_sprite
	# (race_assets_load.c) but never blitted anywhere, and that destination
	# buffer is intentionally left classic-sized (bss.c: "dead asset...
	# left classic-sized"). Scaling the on-disk file would desync it from
	# that fixed-size buffer for no gameplay benefit.
	"POSNUM2.BPK",
}

# Per-track BPK suffixes that are world-space game DATA rather than
# pictures -- bpa.py extracts them as PNGs purely so a human can visually
# inspect them, but the game reads them at a fixed TRX_WIDTH/TRX_HEIGHT (or
# quarter-resolution) size that must stay in lockstep with the *unscaled*
# collision/AI-nav grids and car world coordinates (this project's
# "screen-only scaling" design keeps world space completely untouched). Only
# -IMA.BPK (the actual visual track texture) gets scaled.
SCALE_EXCLUDED_TRACK_SUFFIXES = (
	"-MAS.BPK",  # collision map
	"-VAI.BPK",  # AI navigation map (quarter-resolution)
	"-LR1.BPK",  # wall-sensor map (quarter-resolution)
)

SCALE_ELIGIBLE_MANIFEST_TYPES = {"bpk_png", "bpk_anim_png", "track_visual_png"}


def is_scale_excluded(bpk_name):
	bpk_upper = bpk_name.upper()
	if bpk_upper in SCALE_EXCLUDED_BPK_NAMES:
		return True
	return any(bpk_upper.endswith(suffix) for suffix in SCALE_EXCLUDED_TRACK_SUFFIXES)


def upscale_png_nearest(path, factor):
	img = Image.open(path)
	scaled = img.resize((img.width * factor, img.height * factor), Image.NEAREST)
	scaled.save(path)


def scale_manifest_entries(directory, factor):
	"""
	Upscales every PNG-backed manifest entry in an already-extracted
	directory by `factor`, nearest-neighbor, in place -- except entries
	is_scale_excluded() flags (must stay classic on disk) and entries whose
	manifest type isn't a plain/animated image (palettes, music, track
	metadata, and anything bpa.py already can't safely repack, like
	"bpk_anim_png_norepack" -- see read_norepack_anim_fallback()'s
	docstring -- are left alone automatically by only touching
	SCALE_ELIGIBLE_MANIFEST_TYPES).
	"""
	manifest = load_manifest(directory)
	if manifest is None:
		raise FileNotFoundError(f"No __manifest__.json found in {directory}")

	scaled, skipped_excluded, skipped_type = 0, 0, 0

	for entry in manifest.get("entries", []):
		entry_name = entry["name"]
		entry_type = entry.get("type")

		if entry_type not in SCALE_ELIGIBLE_MANIFEST_TYPES:
			skipped_type += 1
			continue

		if is_scale_excluded(entry_name):
			print(f"note: {entry_name} left classic-resolution (game-logic constraint, see SCALE_EXCLUDED_* in bpa.py)")
			skipped_excluded += 1
			continue

		png_path = directory / f"{entry_name}.png"
		if png_path.exists():
			upscale_png_nearest(png_path, factor)
			scaled += 1
			continue

		frame_paths = sorted(
			p for p in directory.glob(f"{entry_name}.frame*.png")
			if re.match(rf"^{re.escape(entry_name)}\.frame\d+\.png$", p.name)
		)
		if frame_paths:
			for frame_path in frame_paths:
				upscale_png_nearest(frame_path, factor)
			scaled += 1

	print(f"scale summary: {scaled} entries scaled {factor}x, {skipped_excluded} left classic (game-logic constraint), {skipped_type} not image-backed")
	return scaled, skipped_excluded, skipped_type


def scale_archive_set(src_dir, dst_dir, factor):
	"""
	Produces a full `factor`x-scaled copy of every .BPA in src_dir: extracts
	each archive (reusing extract()'s own PNG/manifest export), upscales
	every eligible PNG nearest-neighbor in place, then repacks via pack()'s
	manifest-driven path (so entries bpa.py can't safely repack -- see
	"bpk_anim_png_norepack" -- automatically keep their pristine original
	bytes instead of being corrupted). Both the scaled .BPA files AND the
	upscaled PNG working directories are left in dst_dir, so PNGs are ready
	for hand-retouching before a later `-p`/`--pack` pass.
	"""
	if Image is None:
		raise RuntimeError("Pillow (PIL) is required for --scale mode (pip install pillow)")

	src_dir = pathlib.Path(src_dir).resolve()
	dst_dir = pathlib.Path(dst_dir).resolve()
	dst_dir.mkdir(parents = True, exist_ok = True)

	seen_upper = set()
	bpa_paths = []
	for candidate in sorted(src_dir.glob("*")):
		if candidate.suffix.upper() != ".BPA":
			continue
		key = candidate.name.upper()
		if key in seen_upper:
			continue
		seen_upper.add(key)
		bpa_paths.append(candidate)

	if not bpa_paths:
		raise FileNotFoundError(f"No .BPA files found in {src_dir}")

	# Some archives (IBFILES.BPA's HUD assets, all rendered with whatever
	# palette the current track/car happens to have loaded at the time)
	# carry no .PAL entry of their own, so bpa.py has nothing to decode
	# them with at all -- extract() would skip them as raw binary and
	# scale_manifest_entries() would never see a PNG to upscale. The actual
	# RGB values don't matter for scaling (nearest-neighbor only touches
	# palette *indices*, never colors), so any real 256-color palette from
	# elsewhere in the asset set is a safe stand-in; just need one to exist.
	fallback_palette = None
	for bpa_path in bpa_paths:
		try:
			probe = read_bpa_file(bpa_path)
		except Exception:
			continue
		pal_entries = {name: data for name, data in probe.items() if name.upper().endswith(".PAL")}
		if not pal_entries:
			continue
		pal_name = "INFO2.PAL" if "INFO2.PAL" in pal_entries else sorted(pal_entries.keys())[0]
		fallback_palette = decode_pal(pal_entries[pal_name])
		print(f"note: using {pal_name} from {bpa_path.name} as the fallback palette for archives with none of their own")
		break

	original_cwd = pathlib.Path.cwd()
	totals = {"scaled": 0, "skipped_excluded": 0, "skipped_type": 0}

	try:
		os.chdir(dst_dir)

		for bpa_path in bpa_paths:
			print(f"=== {bpa_path.name} ===")
			extract(bpa_path, all_palettes = False, animate = True, frame_ms = 66, palette_override = None, guess_widths = False, fallback_palette = fallback_palette)

			extracted_dir = pathlib.Path(bpa_path.name + "_dir")
			scaled, skipped_excluded, skipped_type = scale_manifest_entries(extracted_dir, factor)
			totals["scaled"] += scaled
			totals["skipped_excluded"] += skipped_excluded
			totals["skipped_type"] += skipped_type

			pack(None, extracted_dir)

			produced = pathlib.Path(f"{bpa_path.name}.new")
			if not produced.exists():
				raise FileNotFoundError(f"pack() did not produce {produced} for {bpa_path.name}")
			produced.replace(dst_dir / bpa_path.name)
			print(f"wrote {dst_dir / bpa_path.name}")
	finally:
		os.chdir(original_cwd)

	print(
		f"=== scale-dir summary: {len(bpa_paths)} archives, "
		f"{totals['scaled']} entries scaled {factor}x, "
		f"{totals['skipped_excluded']} left classic (game-logic constraint), "
		f"{totals['skipped_type']} not image-backed ==="
	)


def main(args):
	if args.extract:
		if not args.file:
			raise SystemExit("error: --extract requires --file")
		extract(
			pathlib.Path(args.file),
			all_palettes = args.all_palettes,
			animate = not args.no_animate,
			frame_ms = args.frame_ms,
			palette_override = args.palette,
			guess_widths = args.guess_widths,
		)
	if args.pack:
		if not args.dir:
			raise SystemExit("error: --pack requires --dir")
		archive_path = infer_pack_archive(args.file, args.dir)
		pack(archive_path, pathlib.Path(args.dir))
	if args.scale_dir:
		if not args.src_dir or not args.dst_dir:
			raise SystemExit("error: --scale-dir requires --src-dir and --dst-dir")
		scale_archive_set(args.src_dir, args.dst_dir, args.scale_factor if args.scale_factor else 2)

if __name__ == "__main__":
	parser = argparse.ArgumentParser(description='extract files from BPA archives')
	parser.add_argument('-f', '--file', help='path to BPA archive file (required for extract; optional for pack with <ARCHIVE>.BPA_dir)')
	parser.add_argument('-d', '--dir', help='directory with extracted files used by pack mode (PNG/JSON/S3M/XM/CMF.dec)')
	parser.add_argument('--palette', help='force specific palette entry (example: MENU.PAL)')
	parser.add_argument('--all-palettes', action='store_true', help='also export alternate PNG variants using all palettes in archive')
	parser.add_argument('--no-animate', action='store_true', help='disable animated export for known multi-frame BPK assets')
	parser.add_argument('--frame-ms', type=int, default=66, help='reserved for compatibility; currently unused by PNG sequence export')
	parser.add_argument('--guess-widths', action='store_true', help='for unknown BPK dimensions, emit heuristic width variants')
	parser.add_argument('--src-dir', help='directory of original .BPA files (used by --scale-dir)')
	parser.add_argument('--dst-dir', help='destination directory for scaled .BPA files + extracted/upscaled PNGs (used by --scale-dir)')
	parser.add_argument('--scale-factor', type=int, default=None, help='nearest-neighbor scale factor for --scale-dir (default: 2)')
	group = parser.add_mutually_exclusive_group(required=True)
	group.add_argument('-e', '--extract', action='store_true', help='extract entries from BPA and export decoded outputs')
	group.add_argument('-p', '--pack', action='store_true', help='pack PNG/JSON replacements back into a BPA archive copy')
	group.add_argument('-s', '--scale-dir', action='store_true', help='produce a scaled copy of every .BPA in --src-dir into --dst-dir (extract, nearest-neighbor upscale, repack); keeps the upscaled PNGs for later hand-retouching')
	main(parser.parse_args())
