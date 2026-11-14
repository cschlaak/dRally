#ifndef __ASSETS_H
#define __ASSETS_H

enum {
    MENU_BASES4,
    MENU_MAXI1F
};

__POINTER__ dRally_Assets_loadRaw(const char *, const char *, int);
__POINTER__ dRally_Assets_loadDecode(const char *, const char *, int);
void dRally_Assets_loadDecodeX(__POINTER__, const char *, const char *);
__POINTER__ getAssets(int);

#endif // __ASSETS_H
