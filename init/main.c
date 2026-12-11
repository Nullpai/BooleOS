extern void set_gfx_mode(void);
extern void set_text_mode(void);
extern int  wait_key(void);
extern void put_pixel(int x, int y, unsigned char color);
extern void set_palette(unsigned char index, unsigned char r, unsigned char g, unsigned char b);

#define COL_BLACK 0
#define COL_BLUE  1
#define COL_CYAN  3
#define COL_LGRAY 7
#define COL_WHITE 15

void init_booleos_palette(void) {
    set_palette(COL_BLACK, 0, 0, 0);
    set_palette(COL_BLUE, 0, 0, 32);
    set_palette(COL_CYAN, 0, 32, 32);
    set_palette(COL_LGRAY, 48, 48, 48);
    set_palette(COL_WHITE, 63, 63, 63);
}

void fill_rect(int x, int y, int w, int h, unsigned char col) {
    int dx, dy;
    for (dy = 0; dy < h; dy++) {
        for (dx = 0; dx < w; dx++) {
            put_pixel(x + dx, y + dy, col);
        }
    }
}

void draw_window(int x, int y, int w, int h) {
    fill_rect(x, y, w, h, COL_WHITE);
    fill_rect(x, y, w, 13, COL_BLUE);
    fill_rect(x, y, w, 1, COL_BLACK);
    fill_rect(x, y + h - 1, w, 1, COL_BLACK);
    fill_rect(x, y, 1, h, COL_BLACK);
    fill_rect(x + w - 1, y, 1, h, COL_BLACK);
}

void main(void) {
    int mode = 0;
    int key = 0;

    set_gfx_mode();
    init_booleos_palette();

    while (key != 27) {
        fill_rect(0, 0, 320, 200, COL_CYAN);

        if (mode == 0) {
            draw_window(4, 4, 312, 172);
        }
        else {
            draw_window(4, 4, 154, 172);
            draw_window(162, 4, 154, 172);
        }

        fill_rect(0, 180, 320, 20, COL_LGRAY);
        fill_rect(0, 180, 320, 1, COL_BLACK);

        key = wait_key();
        if (key == '1') mode = 1;
        if (key == '2') mode = 0;
    }

    set_text_mode();
}
