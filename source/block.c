#include "block.h"
code ulint SysClock = 11059200;

// 数码管上显示0-9
code char decode_table[] = {
    0x0,//空
    0x10, // 一型
    0x10+0x40, // 7型
    0x10+0x20+0x40, // T型
    0x4+0x8+0x40, // U型
    0x10<<2,// 一型转1
    (0x10>>2)+0x40, // 7型转1
    (0x10>>2)+(0x20>>4)+0x40,//T型转1
    (0x4<<1)+(0x8<<1)+(0x40>>4), // U型转1
    //后面是其它的旋转后的方块...
};
void display()
{
    Seg7Print( 1, 2, 3, 4, 1+4, 2+4, 3+4,4+4);
}

int main()
{
    DisplayerInit();
    SetDisplayerArea(0, 7);
    SetEventCallBack(enumEventSys100mS, display);
    MySTC_Init();
    while (1) {
        MySTC_OS();
    }
}