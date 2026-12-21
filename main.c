#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "user/user.h"
#include "save/save.h"
#include "calculate/calculate.h"
#include "render/render.h"
#include "command/command.h"

/* Returns elapsed milliseconds since program start. */
unsigned int now_ms(time_t start_time) {
    return (unsigned int)(time(NULL) - start_time) * 1000;
}

/* Initializes game state and runs the main input loop until exit. */
int main(void) {
    srand((unsigned int)time(NULL));

    UserState user;
    load_user(&user);

    CatchLog log;
    catch_log_init(&log);

    time_t start_time = time(NULL);
    ModalType modal = MODAL_NONE;
    int biome_page = (int)user.current_biome;
    int inv_page = 0;
    unsigned int last_time_ms = now_ms(start_time);
    char input[128];
    char status_msg[96];
    status_msg[0] = '\0';

    int running = 1;
    do {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        render_frame(&user, &log, modal, biome_page, inv_page, status_msg);

        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        if (!strchr(input, '\n')) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
        input[strcspn(input, "\r\n")] = '\0';

        unsigned int current_ms = now_ms(start_time);
        running = command_handle(&user, &modal, &biome_page, &inv_page, &last_time_ms, current_ms, &log, input, status_msg, (int)sizeof(status_msg));
    } while (running);

    catch_log_clear(&log);
    return 0;
}
