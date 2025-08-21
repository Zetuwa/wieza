#include <iostream>
#include <miniaudio.h>
#include "h/global.h"

int start_menu();

int main()
{

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        return -1;
    }

    start_menu();

    ma_engine_uninit(&engine);
    return 0;
}
