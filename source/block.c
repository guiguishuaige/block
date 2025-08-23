#include "block.h"
code ulint SysClock = 11059200;

// 数码管上显示0-9
code char decode_table[] = {
    0x0, // 空
    0x4, // 一型
    0x10 + 0x40, // 7型
    0x10 + 0x20 + 0x40, // T型
    0x4 + 0x8 + 0x40, // U型
    0x10 << 2, // 一型转1
    (0x10 >> 2) + 0x40, // 7型转1
    (0x10 >> 2) + (0x20 >> 4) + 0x40, // T型转1
    (0x4 << 1) + (0x8 << 1) + (0x40 >> 4), // U型转1
    // 后面是其它的旋转后的方块...
};

const char yi = 1;
const char qi = 2;
const char ti = 3;
const char ui = 4;
char block;
char displayer[8];
char cnt = 0;
void display()
{
    block = yi;
    Seg7Print(displayer[0], displayer[1], displayer[2], displayer[3], displayer[4], displayer[5], displayer[6], displayer[7]);
}
// 每一秒方块下落一格
void move()
{
    displayer[(cnt - 1) % 8] = 0;
    displayer[cnt % 8] = block;
    cnt++;
}

// 每10毫秒检查最底部数码管
int main()
{
    block = yi;
    DisplayerInit();
    SetDisplayerArea(0, 7);
    SetEventCallBack(enumEventSys100mS, display);
    SetEventCallBack(enumEventSys1S, move);
    SetEventCallBack(enumEventSys10mS, check);
    MySTC_Init();
    while (1) {
        MySTC_OS();
    }
}