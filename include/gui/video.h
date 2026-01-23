#ifndef MASTERSYSTEMEMULATOR_VIDEO_H
#define MASTERSYSTEMEMULATOR_VIDEO_H

void init_video();
void yield_video();
void cleanup_video();

void refresh_screen();
void refresh_line();

extern float main_scale;

#endif //MASTERSYSTEMEMULATOR_VIDEO_H