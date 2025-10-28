#include "fsm.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"




/**********************************************/
/********************
 *  Instantiations  *
 *******************/

static fsm_context_type     fsm_context ;
static QueueHandle_t        fsm_event_queue ;


/**********************************************/
static const char *TAG = "FSM";
static inline void change_state(fsm_state_type new_state)
{
    ESP_LOGI(TAG, "State change: %d -> %d", fsm_context.state, new_state);
    fsm_context.state = new_state;
    fsm_context.state_enter_tick = xTaskGetTickCount();
}


/**********************************************/
void fsm_task()
{

    change_state(ST_BOOT);

    for(;;)
    {
        if(xQueueReceive(fsm_event_queue, &event, pdMS_TO_TICKS(50)) == pdTRUE)
        {
            switch (fsm_context)
            {
                case (ST_BOOT):
                    if (event == EV_BOOT_DONE)      {change_state(ST_INIT);}
                    break;
                case (ST_INIT):
                    if (event == EV_INIT_OK)        {change_state(ST_DISARMED);}
                    else if (event == EV_INIT_FAIL) {change_state(ST_FAILSAFE);}
                    break;
                case (ST_DISARMED):
                    if (event == EV_ARM_CMD)        {change_state(ST_PREPARE);}
                    break;
                case (ST_PREPARE):
                    if (event == EV_PREPARE_OK)     {change_state(ST_ARMED);}
                    else if (event == EV_PREPARE_FAIL){change_state(ST_DISARMED);}
                    break;
                case (ST_ARMED):
                    if (event == EV_TAKEOFF_CMD)    {change_state(ST_TAKEOFF);}
                    else if (event == EV_DISARM_CMD){change_state(ST_DISARMED);}
                    break;
                case (ST_TAKEOFF):
                    if (event == EV_TAKEOFF_OK)     {change_state(ST_FLYING);}
                    else if (event == EV_TAKEOFF_FAIL){change_state(ST_LANDING);}
                    break;
                case (ST_FLYING):
                    if (event == EV_LAND_CMD)       {change_state(ST_LANDING);}
                    break;
                case (ST_LANDING):
                    if (event == EV_LAND_OK)        {change_state(ST_DISARMED);}
                    else if (event == EV_LAND_FAIL) {change_state(ST_FAILSAFE);}
                    break;
                case (ST_FAILSAFE):
                    // handle failsafe recovery 
                    break;
                default:
                    ESP_LOGW(TAG, "Unhandled state: %d", fsm_context.state);
                    break;  
            }
        }
    }
}

/**********************************************/

/*
    Setup FSM requirements:
        - Initialize global FSM State
        - Initialize Event Queue
*/
void fsm_init()
{
    // initialize context
    fsm_context.state = ST_BOOT;
    fsm_context.state_enter_tick = xTaskGetTickCount();

    // create event queue
    fsm_event_queue = xQueueCreate(10, sizeof(fsm_event_type));
}
/**********************************************/

void fsm_start()
{
    xTaskCreate(fsm_task, "FSM Task", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY, NULL);
}

void fsm_post_event(fsm_event_type event)
{

}

