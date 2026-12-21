#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "user.h"
#include "save.h"
#include "calculate.h"
#include "render.h"
#include "command.h"

#define AUTO_SAVE_MS 180000

unsigned int now_ms(void) {
    return (unsigned int)time(NULL) * 1000;
}

int main(void) {
    srand((unsigned int)time(NULL));

    UserState user;
    load_user(&user);

    CatchLog log;
    catch_log_init(&log);

    ModalType modal = MODAL_NONE;
    unsigned int last_time_ms = now_ms();
    unsigned int last_save_ms = last_time_ms;
    char input[128];
    char status_msg[96];
    status_msg[0] = '\0';

    while (1) {
        system("cls");
        render_frame(&user, &log, modal, status_msg);

        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        input[strcspn(input, "\r\n")] = '\0';

        unsigned int current_ms = now_ms();
        calculate_catches(&user, &last_time_ms, current_ms, &log);

        int running = command_handle(&user, &modal, input, status_msg, (int)sizeof(status_msg));

        if (current_ms - last_save_ms >= AUTO_SAVE_MS) {
            save_user(&user);
            last_save_ms = current_ms;
        }

        if (!running) {
            save_user(&user);
            break;
        }
    }

    return 0;
}
