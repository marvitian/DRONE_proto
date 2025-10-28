
#ifndef FSM_H
#define FSM_H

#include "freertos/FreeRTOS.h"

/*
 * States used by the FSM implementation in fsm.c
 * (match ST_* identifiers used throughout fsm.c)
 */
typedef enum {
    ST_BOOT = 0,
    ST_INIT,
    ST_DISARMED,
    ST_PREPARE,
    ST_ARMED,
    ST_TAKEOFF,
    ST_FLYING,
    ST_LANDING,
    ST_FAILSAFE,
} fsm_state_type;

/*
 * Events used by the FSM implementation in fsm.c
 */
typedef enum {
    EV_NONE = 0,
    EV_BOOT_DONE,
    EV_INIT_OK,
    EV_INIT_FAIL,
    EV_ARM_CMD,
    EV_PREPARE_OK,
    EV_PREPARE_FAIL,
    EV_TAKEOFF_CMD,
    EV_TAKEOFF_OK,
    EV_TAKEOFF_FAIL,
    EV_LAND_CMD,
    EV_LAND_OK,
    EV_LAND_FAIL,
    EV_DISARM_CMD,
    EV_FAULT,
    EV_TIMEOUT,
} fsm_event_type;

/* Context kept by the FSM */
typedef struct {
    fsm_state_type state;
    TickType_t state_enter_tick; /* for timeouts */
} fsm_context_type;

/* API */
void fsm_init(void);
void fsm_start(void);
void fsm_post_event(fsm_event_type event);

#endif /* FSM_H */

