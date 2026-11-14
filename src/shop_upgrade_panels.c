#include "drally.h"
#include "drally_fonts.h"
#include "drally_structs_fixed.h"
#include "drally_structs_free.h"
#include "watcom106.h"
#include "assets.h"



// ENGINES
static const char40 engine_installed_text[4][6] = {
	[0] = {
		[0] = "[4 cylinder motor installed",
		[1] = "",
		[2] = "This engine genie will let you",
		[3] = "win. It will grant your boy racer",
		[4] = "wishes.",
		[5] = ""
	},
	[1] = {
		[0] = "[Enhanced 4 cylinder installed",
		[1] = "",
		[2] = "Now any bitter regrets are in the",
		[3] = "past, just blurred, sweet street-",
		[4] = "lights speeding past fast.",
		[5] = ""
	},
	[2] = {
		[0] = "[V6 Injection motor installed",
		[1] = "",
		[2] = "If speeding is the 8th deadly sin,",
		[3] = "with this babe under your hood,",
		[4] = "you are now past redemption.",
		[5] = ""
	},
	[3] = {
		[0] = "[V8 Turbo Injection",
		[1] = "",
		[2] = "Gleaming pistons pumping in chorus",
		[3] = "with your hungry heart. This sweet",
		[4] = "symbiosis can cause addiction.",
		[5] = ""
	}
};

// TIRES
static const char40 tires_installed_text[4][6] = {
	[0] = {
		[0] = "[Trackmaster 155 bought",
		[1] = "",
		[2] = "Warp 9, Captain. No problems with",
		[3] = "traction now. The finish line,",
		[4] = "she's closing fast.",
		[5] = ""
	},
	[1] = {
		[0] = "[Roadrunner NS 175 bought",
		[1] = "",
		[2] = "On these wheels, your vehicle",
		[3] = "starts like a nuclear blast, and",
		[4] = "stops you like a cardiac arrest.",
		[5] = ""
	},
	[2] = {
		[0] = "[Slidestop 200 bought",
		[1] = "",
		[2] = "Now fast talk to that asphalt,",
		[3] = "motormouth. Time to make some",
		[4] = "beautiful automobile poetry.",
		[5] = ""
	},
	[3] = {
		[0] = "[Racer-X230 bought",
		[1] = "",
		[2] = "Smart move, motorman. Now get out",
		[3] = "there, and do some dashing, dare-",
		[4] = "devilish damage.",
		[5] = ""
	}
};

static const char40 armor_installed_text[4][6] = {
	[0] = {
		[0] = "[Steel Triumph bought",
		[1] = "",
		[2] = "Straight from the best R&D Labs,",
		[3] = "shielding Steel Triumph gives you",
		[4] = "that extra edge you crave.",
		[5] = ""
	},
	[1] = {
		[0] = "[FerroChromium Armor",
		[1] = "",
		[2] = "Deflects bullets, and most other",
		[3] = "bad stuff that goes bang in the",
		[4] = "night, too.",
		[5] = ""
	},
	[2] = {
		[0] = "[Titanium Plates installed",
		[1] = "",
		[2] = "Shiny hard stuff. No explosive can",
		[3] = "shadow its tanning radiance. Don't",
		[4] = "forget your shades!",
		[5] = ""
	},
	[3] = {
		[0] = "[Accesteel Armor installed",
		[1] = "",
		[2] = "Not even a shell-shock serious",
		[3] = "bazooka can faze the cool mirror",
		[4] = "beauty of Accesteel.",
		[5] = ""
	}
};

static const char40 tires_offer_text[4][6] = {
	[0] = {
		[0] = "[Trackmaster 155",
		[1] = "",
		[2] = "These wheels will let you do some",
		[3] = "rapid fire cornerings on that",
		[4] = "shimmering silver street.",
		[5] = ""
	},
	[1] = {
		[0] = "[Roadrunner NS 175",
		[1] = "",
		[2] = "With these fat tires, you'll shoot",
		[3] = "from the starting-line like a",
		[4] = "blood lusting bullet.",
		[5] = ""
	},
	[2] = {
		[0] = "[Slidestop 200",
		[1] = "",
		[2] = "These fat bottomed tires'll kiss",
		[3] = "the road like crazy, they just",
		[4] = "can't get enough. They're hot.",
		[5] = ""
	},
	[3] = {
		[0] = "[Racer-X230",
		[1] = "",
		[2] = "Zorro's Zs were nothing. Carve",
		[3] = "your whole signature, to the",
		[4] = "rainbow-oiled road, doing 160.",
		[5] = ""
	}
};

static const char40 armor_offer_text[4][6] = {
	[0] = {
		[0] = "[Steel Triumph Plating",
		[1] = "",
		[2] = "Steel Triumph won't stop the hurt,",
		[3] = "but it just might keep you in one",
		[4] = "piece to the finish line.",
		[5] = ""
	},
	[1] = {
		[0] = "[FerroChromium Armor",
		[1] = "",
		[2] = "What the rival guns give, this",
		[3] = "armor can take, but you'd better",
		[4] = "shoot back, there's a limit.",
		[5] = ""
	},
	[2] = {
		[0] = "[Titanium Plating",
		[1] = "",
		[2] = "See this big gun; see this armor.",
		[3] = "[BANG!{ Now see the armor. Smile to",
		[4] = "your reflection. Looking good.",
		[5] = ""
	},
	[3] = {
		[0] = "[Accesteel Armor",
		[1] = "",
		[2] = "All but the most extreme shots",
		[3] = "bounce off like hail on hard",
		[4] = "concrete.",
		[5] = ""
	}
};

static const char40 MaxUpgrades[3][6] = {
	[0] = {
		[0] = "[NO MORE ENGINE UPGRADES",
		[1] = "",
		[2] = "You've got the most beastly motor",
		[3] = "monster this vehicle can carry.",
		[4] = "Hear its powerful & sublime sound.",
		[5] = ""
	},
	[1] = {
		[0] = "[NO MORE TIRE UPGRADES",
		[1] = "",
		[2] = "You've got the best fat, sticky",
		[3] = "tires this vehicle can boast. You",
		[4] = "are in close touch with the road.",
		[5] = ""
	},
	[2] = {
		[0] = "[NO MORE ARMOR UPGRADES",
		[1] = "",
		[2] = "You got the best shining knight's",
		[3] = "armor this warhorsepower chariot",
		[4] = "can carry to any road battle.",
		[5] = ""
	}
};


static void blit_upgrade_base_panel(int dst_offx, int dst_offy, int type){

	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(dst_offx, dst_offy), getAssets(MENU_BASES4)+0x2400*type, 0x60, 0x60);
}

static void blit_max_upgrade_badge(int idx, int dst_offx, int dst_offy, int type){

	menu_blit(VESA101_ACTIVESCREEN_PTR+MENU_XY(dst_offx, dst_offy), getAssets(MENU_MAXI1F)+0x6000*type+0x1800*idx, 0x60, 0x40);
}

static void draw_price_text(int price, int dst_x, int dst_y){

	char 		price_str[0x14];
	char 		text[0x14];

	itoa_watcom106(price, price_str, 0xa);
	strcat(strcpy(text, "$"), price_str);
	font_render_solid(text, MENU_XY(font_text_width_solid(text)+dst_x, dst_y));
}

static void draw_upgrade_panel_common(int current_level, int panel_x, int panel_type, int max_level, int frame_index, __POINTER__ frame_sheet, int next_upgrade_price, const char40 * info_lines){

	const int panel_y = 253;
	const int icon_y = 269;
	const int price_y = 335;

	blit_upgrade_base_panel(panel_x, panel_y, panel_type);

	if(current_level != max_level){

		frame96_blit(panel_x, icon_y, frame_index, frame_sheet);
		draw_price_text(next_upgrade_price, panel_x, price_y);
	}
	else {

		blit_max_upgrade_badge(current_level, panel_x, icon_y, panel_type);
	}

	ui_dialog_frame_draw(144, 114, 384, 119, 1);
	VESA101_16X16_FORMAT_PRINT(info_lines[0], 170, 124);
	VESA101_16X16_FORMAT_PRINT(info_lines[1], 170, 140);
	VESA101_16X16_FORMAT_PRINT(info_lines[2], 170, 156);
	VESA101_16X16_FORMAT_PRINT(info_lines[3], 170, 172);
	VESA101_16X16_FORMAT_PRINT(info_lines[4], 170, 188);
	VESA101_16X16_FORMAT_PRINT(info_lines[5], 170, 204);
}

/*
	The shop's panel of one upgrade (UPGRADE_ENGINE/_TIRE/_ARMOR): what the
	next level does and costs -- or, with installed set, the level just bought
	and what the next one would cost.
*/
void shop_upgrade_panel_draw(int type, int installed){

	static const int 	panel_x[3] = { 16, 120, 224 };
	int 				level, n_upgrades, frame;
	const __DWORD__ * 	prices;
	const char40 * 		offer_text;
	const char40 * 		installed_text;
	const char40 * 		info_lines;
	__POINTER__ 		frames;
	racer_t * 			player_racer;
	const cardata_t * 	car_data;

	player_racer = &racers_table[player_racer_idx];
	car_data = &car_data_table[player_racer->car];

	switch(type){
	case UPGRADE_ENGINE:
		level = player_racer->engine;
		n_upgrades = car_data->n_engine_upgrades;
		prices = car_data->price_engine_upgrades;
		frame = shop_engine_anim_frame;
		frames = bpk_engine_frames[level];
		offer_text = car_data->txt_engine_upgrades[level];
		installed_text = engine_installed_text[level];
		break;
	case UPGRADE_TIRE:
		level = player_racer->tires;
		n_upgrades = car_data->n_tire_upgrades;
		prices = car_data->price_tire_upgrades;
		frame = shop_tires_anim_frame;
		frames = bpk_tire_frames[level];
		offer_text = tires_offer_text[level];
		installed_text = tires_installed_text[level];
		break;
	default:
		level = player_racer->armor;
		n_upgrades = car_data->n_armor_upgrades;
		prices = car_data->price_armor_upgrades;
		frame = shop_armor_anim_frame;
		frames = bpk_armor_frames[level];
		offer_text = armor_offer_text[level];
		installed_text = armor_installed_text[level];
		break;
	}

	if(installed) info_lines = installed_text;
	else info_lines = (level < n_upgrades) ? offer_text : MaxUpgrades[type];

	draw_upgrade_panel_common(installed ? level : level-1, panel_x[type], type, n_upgrades-1, frame, frames,
							  prices[installed ? level+1 : level], info_lines);
}
