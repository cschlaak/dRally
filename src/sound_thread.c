#include "drally.h"
#include "sound_internal.h"

// notes
#define NOTE_C			0x0
#define NOTE_CSHARP		0x1
#define NOTE_D			0x2
#define NOTE_DSHARP		0x3
#define NOTE_E			0x4
#define NOTE_F			0x5
#define NOTE_FSHARP		0x6
#define NOTE_G			0x7
#define NOTE_GSHARP		0x8
#define NOTE_A			0x9
#define NOTE_ASHARP		0xa
#define NOTE_B			0xb

const __WORD__ st3_periods[12] = { 1712, 1616, 1524, 1440, 1356, 1280, 1208, 1140, 1076, 1016, 960, 907 };

	unpacked_t 	Unpacked;

__BYTE__ s3m_pattern_break = 0;
__BYTE__ s3m_do_tick = 1;
__BYTE__ s3m_tick = 0;
__BYTE__ s3m_speed_mult = 1;
__BYTE__ s3m_row = 0;
__BYTE__ s3m_jump_row = 0;
__BYTE__ s3m_jump_order = 0;
__BYTE__ s3m_break_row = 0;
__POINTER__ PACKED_PATTERN;
#define PACKED_WHAT	pack_what.val



__WORD__ s3m_ch_instrument[16] = {0};
__WORD__ s3m_ch_period[16] = {0};
__BYTE__ s3m_ch_volume[16] = {0};
__BYTE__ cmd_cmd_mem[16] = {0};
__BYTE__ cmd_info_mem[16] = {0};
__BYTE__ s3m_ch_flags[16] = {0};
__BYTE__ s3m_ch_effect_mem[16] = {0};
__BYTE__ s3m_ch_effect_arg[16] = {0};
__WORD__ s3m_porta_target = 0;
__BYTE__ s3m_ch_retrig[16] = {0};
__BYTE__ s3m_ch_tremor[16] = {0};
__WORD__ s3m_ch_packed_vol[16] = {0};
__WORD__ s3m_ch_packed_note[16] = {0};
__WORD__ s3m_ch_porta_period[16] = {0};
__BYTE__ s3m_ch_vib_pos[16] = {0};
__BYTE__ s3m_ch_trem_pos[16] = {0};
__WORD__ s3m_ch_porta_mem[16] = {0};





static __DWORD__ note_frequency_from_period(__WORD__ note_period, int finetune){

	__DWORD__ 		frequency;

	frequency = 0;
	if(note_period != 0){

//		period_oct 		= A1>>4;
//		note_st3period 	= 8363*16*period_oct/Finetune;
//		note_herz 		= 0xda7600/note_st3period;
//		reg_eax 			= (1+8363*note_herz/1400)/2;
		//reg_eax 			= 3*note_herz;	// ~

		frequency = (0xda76000ULL*finetune)/(note_period*0x5780);
		frequency = (frequency>>1)+(frequency&1);
	}

	return frequency;
}

__DWORD__ s3m_note_frequency(__WORD__ note_period){

	return note_frequency_from_period(note_period, Music.c2spd[s3m_ch_instrument[tmp_chn]]);
}

static void s3m_channel_reset(__BYTE__ n){

	s3m_ch_instrument[n] = 0;
	s3m_ch_period[n] = 0;
	s3m_ch_volume[n] = 0;
	cmd_cmd_mem[n] = 0;
	cmd_info_mem[n] = 0;
	s3m_ch_flags[n] = 0;
	s3m_ch_effect_mem[n] = 0;
	s3m_ch_effect_arg[n] = 0;
	s3m_ch_retrig[n] = 0;
	s3m_ch_tremor[n] = 0;
	s3m_ch_packed_vol[n] = 0;
	s3m_ch_packed_note[n] = 0;
	s3m_ch_porta_period[n] = 0;
	s3m_ch_porta_mem[n] = 0;
	s3m_ch_vib_pos[n] = 0;
	s3m_ch_trem_pos[n] = 0;
}

void sound_thread_init(void){

	S3M_Position.Order = 0;
	s3m_pattern_break = 0;
	s3m_do_tick = 1;
	S3M_Position.Row = 0;
	s3m_tick = 0;
	s3m_speed_mult = 1;
	s3m_row = 0;
	s3m_jump_row = 0;
	s3m_jump_order = 0;
	s3m_break_row = 0;
	s3m_porta_target = 0;

	tmp_chn = -1;
	while(++tmp_chn < 0x10) s3m_channel_reset(tmp_chn);

	sound_tick();
}

void sound_thread_tick(void){

	int 	hi_channel_id;

	if(S3M_UpdatePosition != 0){

		S3M_Position.Order = S3M_NewPosition.Order;
		s3m_row = S3M_NewPosition.Row;
		if(s3m_row > 0x3f) s3m_row = 0x3f;
		s3m_pattern_break = 0;
		s3m_do_tick = 1;
		S3M_UpdatePosition = 0;
	}

	if(s3m_tick == 0){

		if(s3m_do_tick == 1){
			
			while(1){

				if(s3m_pattern_break == 0){

					if((S3M_Position.Order >= Music.n_orders)||(Music.orders[S3M_Position.Order] == 0xff)){

						hi_channel_id = Sound.sfx.data ? Sound.msx.channels-1 : 0x10;
						tmp_chn = -1;
						while(++tmp_chn <= hi_channel_id){

							s3m_channel_reset(tmp_chn);
							ch_sample_id[tmp_chn] = 0xffff;
							ch_sample_offset[tmp_chn] = 0;
							ch_note_freq[tmp_chn] = 0;
							ch_volume[tmp_chn] = 0;
							ch_sample_ptr[tmp_chn] = 0;
						}

						S3M_Position.Order = 0;
						S3M_Position.Row = 0;
						s3m_speed_mult = 1;
						s3m_row = 0;
						s3m_jump_order = 0;
						s3m_break_row = 0;
						s3m_porta_target = 0;
						s3m_jump_row = 0;
					}
				}
				else {

					S3M_Position.Order--;
					s3m_pattern_break = 0;
					break;
				}

				if(Music.orders[S3M_Position.Order] != 0xfe){

					if(Music.orders[S3M_Position.Order] == 0xff) S3M_Position.Order = 0; // ???
					break;
				}
				S3M_Position.Order++;
			}

			PACKED_PATTERN = Music.patterns[Music.orders[S3M_Position.Order]];
			S3M_Position.Order++;
			S3M_Position.Row = 0;

			while(s3m_row--||++s3m_row){

				while((PACKED_WHAT = *PACKED_PATTERN++) != 0){

					if(PACKED_WHAT&0x20) PACKED_PATTERN += 2;
					if(PACKED_WHAT&0x40) PACKED_PATTERN++;
					if(PACKED_WHAT&0x80) PACKED_PATTERN += 2;
				}

				S3M_Position.Row++;
			}

			s3m_do_tick = 0;
		}

		tmp_chn = -1;
		while(++tmp_chn < 0x10) cmd_cmd_mem[tmp_chn] = 0;

		while((PACKED_WHAT = *PACKED_PATTERN++)){

			Unpacked.note = 0;
			Unpacked.instrument = 0;

			if((tmp_chn = Music.ch_map[PACKED_WHAT&0x1f]) == 0xff){

				if((PACKED_WHAT&0x20) != 0) PACKED_PATTERN += 2;
				if((PACKED_WHAT&0x40) != 0) PACKED_PATTERN++;
				if((PACKED_WHAT&0x80) != 0) PACKED_PATTERN += 2;
			}
			else {

				if((PACKED_WHAT&0x20) != 0){
					
					Unpacked.note = *PACKED_PATTERN++;

					if(Unpacked.note == 0xfe) ch_sample_id[tmp_chn] = 0xffff;

					Unpacked.instrument = *PACKED_PATTERN++;

					if(Unpacked.instrument > SampleLib.n_msx_samples) Unpacked.instrument = 0;
				}

				if((PACKED_WHAT&0x40) != 0) Unpacked.volume = *PACKED_PATTERN++;

				if((PACKED_WHAT&0x80) != 0){
					
					Unpacked.cmd_cmd = *PACKED_PATTERN++;
					Unpacked.cmd_info = *PACKED_PATTERN++;
					
					if(Unpacked.cmd_cmd == 7){

						if(Unpacked.cmd_info == 0) Unpacked.cmd_info = cmd_info_mem[tmp_chn];

						if(Unpacked.note == 0){

							if(s3m_ch_porta_period[tmp_chn] == 0){
								
								Unpacked.cmd = 0;
							}
						}
						else {

							if((Unpacked.instrument == 0)&&(s3m_ch_instrument[tmp_chn] == 0)){

									Unpacked.cmd = 0;
									PACKED_WHAT &= 0xdf;	// 1101:1111b
							}
							else {

								s3m_ch_porta_period[tmp_chn] = (0x10*st3_periods[Unpacked.note_note])>>Unpacked.note_octave;
								Unpacked.note = 0;
								if(Unpacked.instrument == 0) PACKED_WHAT &= 0xdf;	// 1101:1111b
							}
						}
					}
					else if(Unpacked.cmd_cmd == 0x13){

						if((Unpacked.cmd_info>>4) == 0xd){

							s3m_ch_retrig[tmp_chn] = Unpacked.cmd_info&0xf;
							if(s3m_ch_retrig[tmp_chn] != 0) s3m_ch_retrig[tmp_chn] = 0xf;
							s3m_ch_packed_vol[tmp_chn] = (PACKED_WHAT<<8)+Unpacked.volume;
							PACKED_WHAT &= 0x9f;	//	1001:1111b
							s3m_ch_packed_note[tmp_chn] = (Unpacked.note<<8)+Unpacked.instrument;
						}
						
					}
				}

				if((PACKED_WHAT&0x20) != 0){
					
					if(Unpacked.instrument != 0){

						s3m_ch_instrument[tmp_chn] = Unpacked.instrument;
						s3m_ch_volume[tmp_chn] = Music.volume[Unpacked.instrument];
					}
					else {

						Unpacked.instrument = (__BYTE__)s3m_ch_instrument[tmp_chn];

						if(Unpacked.instrument <= SampleLib.n_msx_samples){

							if((Unpacked.note == 0xff)||(Unpacked.note == 0)){
								
								s3m_ch_volume[tmp_chn] = Music.volume[Unpacked.instrument];
							}
						}
						else {

							Unpacked.note = 0;
							Unpacked.instrument = 0;
							PACKED_WHAT &= 0xdf;	// 1101:1111b
						}
					}

					if((Unpacked.note != 0xff)&&(Unpacked.note != 0)){

						s3m_ch_period[tmp_chn] = (0x10*st3_periods[Unpacked.note_note])>>Unpacked.note_octave;
						ch_sample_id[tmp_chn] = Unpacked.instrument;
					}
				}

				if((PACKED_WHAT&0x40) != 0) s3m_ch_volume[tmp_chn] = Unpacked.volume;

				if((PACKED_WHAT&0x80) != 0){

					s3m_effect_row(Unpacked.cmd_cmd-1);
					cmd_cmd_mem[tmp_chn] = Unpacked.cmd_cmd;
					cmd_info_mem[tmp_chn] = Unpacked.cmd_info;
				}

        		if(s3m_porta_target != 0){
					ch_note_freq[tmp_chn] = note_frequency_from_period(s3m_ch_period[tmp_chn], s3m_porta_target);
					s3m_porta_target = 0;
				}
				else {
					ch_note_freq[tmp_chn] = s3m_note_frequency(s3m_ch_period[tmp_chn]);
				}
				ch_volume[tmp_chn] = 0x10*Music.global_volume*s3m_ch_volume[tmp_chn];
			}
        }

		S3M_Position.Row++;
        if(S3M_Position.Row >= 0x40) s3m_do_tick = 1;
		s3m_tick = Music.speed*s3m_speed_mult;
	}

	if(s3m_tick != 0){

		tmp_chn = -1;
		while(++tmp_chn < 0x10){

			if(cmd_cmd_mem[tmp_chn] != 0){

				Unpacked.cmd_cmd = cmd_cmd_mem[tmp_chn];
				Unpacked.cmd_info = cmd_info_mem[tmp_chn];
				s3m_effect_tick(Unpacked.cmd_cmd-4);
			}
		}

		s3m_speed_mult = 1;
		s3m_tick--;
	}
}
