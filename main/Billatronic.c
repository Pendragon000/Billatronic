#include "wroom.h"
#include "wrover.h"

// À changer selon que ESP on utilise
#define BUILD_WROVER 1
#define TAG "billatronic"




void app_main(void)
{
#if BUILD_WROVER
    wrover_main();
#else
    wroom_main();
#endif
}

