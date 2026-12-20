#include "api/routes/orderRoutes.h"

void submitOrderRoute(crow::SimpleApp& app){
    CROW_ROUTE(app, "/api/orders")(
            []()
            {
            
            }
            )
}
