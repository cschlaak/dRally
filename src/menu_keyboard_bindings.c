#include "drally.h"
#include "drally_structs_free.h"
#include "drally_fonts.h"




void menu_keyboard_bindings_show(void){

	int 	selection;


	controls_labels_build();

	while(1){

		memcpy(VESA101_ACTIVESCREEN_PTR+MENU_XY(0, 105), VESA101_BACKGROUND+MENU_XY(0, 105), MENU_W*262);
		menu_box_draw(0, 0);
		menu_box_draw(3, 0);
		menu_box_draw(6, 1);
		VESA101_PRESENTSCREEN();
		selection = menu_selection_loop_run(6);

		switch(selection+1){
		case 0:
			if(controls_key_config_validate() == 1) selection = 0;
			break;
		case 1:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0x79, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for accelerate...", MENU_XY(305, 134));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.accelerate = input_poll_key();

				if((kb_control.accelerate != 0)&&(kb_control.accelerate != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][0], "Accelerate    ");
			strcat(menu_row_labels[6][0], key_label_table+0xf*kb_control.accelerate);
			break;
		case 2:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0x95, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for brake...", MENU_XY(305, 162));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.brake = input_poll_key();
			
				if((kb_control.brake != 0)&&(kb_control.brake != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][1], "Brake        ");
			strcat(menu_row_labels[6][1], key_label_table+0xf*kb_control.brake);
			break;
		case 3:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0xb1, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for left steer...", MENU_XY(305, 190));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.steer_left = input_poll_key();
			
				if((kb_control.steer_left != 0)&&(kb_control.steer_left != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][2], "Steer Left    \xfa\xfa");
			strcat(menu_row_labels[6][2], key_label_table+0xf*kb_control.steer_left);
			break;
		case 4:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0xcd, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for right steer...", MENU_XY(305, 218));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.steer_right = input_poll_key();

				if((kb_control.steer_right != 0)&&(kb_control.steer_right != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][3], "Steer Right   \xfa\xfa\xfa\xfa\xfa\xfa");
			strcat(menu_row_labels[6][3], key_label_table+0xf*kb_control.steer_right);
			break;
		case 5:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0xe9, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for turbo boost...", MENU_XY(305, 246));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.turbo_boost = input_poll_key();
			
				if((kb_control.turbo_boost != 0)&&(kb_control.turbo_boost != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][4], "Turbo Boost  \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
			strcat(menu_row_labels[6][4], key_label_table+0xf*kb_control.turbo_boost);
			break;
		case 6:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0x105, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for machine gun...", MENU_XY(305, 274));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.machine_gun = input_poll_key();
				
				if((kb_control.machine_gun != 0)&&(kb_control.machine_gun != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][5], "Machine Gun  \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
			strcat(menu_row_labels[6][5], key_label_table+0xf*kb_control.machine_gun);
			break;
		case 7:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0x121, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for drop mine...", MENU_XY(305, 302));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.drop_mine = input_poll_key();

				if((kb_control.drop_mine != 0)&&(kb_control.drop_mine != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][6], "Drop Mine    \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
			strcat(menu_row_labels[6][6], key_label_table+0xf*kb_control.drop_mine);
			break;
		case 8:
			menu_box_draw(0, 0);
			menu_box_draw(3, 0);
			menu_box_draw(6, 0);
			ui_dialog_frame_draw(0x127, 0x13d, 0x143, 0x30, 1);
			font_render_text(bpk_f_sma3a, &font_props_small, "Press a key for horn...", MENU_XY(305, 330));
			VESA101_PRESENTSCREEN();

			while(1){

				kb_control.horn = input_poll_key();

				if((kb_control.horn != 0)&&(kb_control.horn != 0xaa)) break;
			}

			input_poll_char();
			input_poll_key();
			strcpy(menu_row_labels[6][7], "Horn        \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa");
			strcat(menu_row_labels[6][7], key_label_table+0xf*kb_control.horn);
			break;
		case 9:
			if(controls_key_config_validate() != 1){

				menu_boxes[6].row_i = 0;

				while(1){

					if(menu_row_enabled[6][menu_boxes[6].row_i] != 0) break;
					// advance to the next enabled row, wrapping around
					if((int)menu_boxes[6].row_i >= (int)(menu_boxes[6].row_n-1)){

						menu_boxes[6].row_i = 0;
					}
					else {
					
						menu_boxes[6].row_i++;
					}
				}

				selection = -1;
			}
			break;
		default:
			break;
		}

		if(selection == -1) break;
	}
}
