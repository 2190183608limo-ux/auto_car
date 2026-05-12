#ifndef __ROUTE_H__
#define __ROUTE_H__

#include "main.h"

#include <stdint.h>

typedef enum {
    ACTION_RIGHT,
    ACTION_LEFT,
    ACTION_STRAIGHT
} RouteAction_t;

void Route_Set(const RouteAction_t *actions, uint8_t num);
void Route_Reset(void);
uint8_t Route_Step(void);
void route1(void);
void route2(void);
void route3(void);
void route4(void);
void route5(void);



#endif /* __ROUTE_H__ */


