/* The CUI component gallery app. */
#include <cui/cui_app.h>
#include "gallery_ui.h"

/* 修改：流星 2026-11-30 内置字体没有汉字，加载系统中文字体作为回退，
 * 让输入法和粘贴进来的中文能正常显示。 */
static void gallery_load_cjk(cui_ctx *ui) {
    static const char *paths[] = {
        "C:/Windows/Fonts/msyh.ttc",                 /* 微软雅黑 */
        "C:/Windows/Fonts/simhei.ttf",               /* 黑体 */
        "C:/Windows/Fonts/simsun.ttc",               /* 宋体 */
        "/System/Library/Fonts/PingFang.ttc",        /* macOS 苹方 */
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",  /* Linux Noto */
    };
    cui_font cjk = -1;
    for (int i = 0; i < (int)(sizeof paths / sizeof paths[0]) && cjk < 0; i++)
        cjk = cui_font_load_file(ui, paths[i]);
    if (cjk < 0) return;
    cui_font_add_fallback(ui, CUI_FONT_BODY, cjk);
    cui_font_add_fallback(ui, CUI_FONT_MEDIUM, cjk);
    cui_font_add_fallback(ui, CUI_FONT_DISPLAY, cjk);
    cui_font_add_fallback(ui, CUI_FONT_MONO, cjk);
}

static void frame(cui_ctx *ui, void *user) {
    static bool cjk_loaded;   /* 修改：流星 2026-11-30 只在第一帧加载一次 */
    if (!cjk_loaded) { cjk_loaded = true; gallery_load_cjk(ui); }
    gallery_frame(ui, user);
}

int main(void) {
    static gallery g;
    gallery_init(&g);
    return cui_app_run(&(cui_app_desc){ .title = "CUI Gallery", .width = 1240, .height = 820, .min_width = 720, .min_height = 480 }, frame, &g);
}
