# System Architecture Document

## States 

| State      |Purpose       |
|------------|--------------|
| BOOT       | Boot sequence. | 
| INIT       | Prepare system |
| DISARMED   | Safe idle      |
| PREPARE    | Calibrate      |  
| ARMED      | Ready to fly   | 
| FLYING     | Normal Control | 
| LANDING    | Auto Land      | 
| FAILSAFE   | Minimize risk immediately | 


## Task analysis

### Absolute tasks
- FSM_handler
    - Owns state  
    - evaluate guards 
    - posts transitions 
- Controller_input_handler
    - Decodes instructions (eventually recieved by RC)
    - Publish setpoints
- Estimator
    - Estimator
        - Accelerometer and Gyro readings

