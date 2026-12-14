#include "services/router_service.h"
#include "presentation/menu.h"

int main(void) {
    Router router = initRouter();
    runMenu(&router);
    destroyRouter(&router);   /* free all remaining packets */
    return 0;
}
