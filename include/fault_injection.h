
#ifndef FAULT_INJECTION_H
#define FAULT_INJECTION_H

typedef enum
{
    FAULT_NONE = 0,
    FAULT_OUT_OF_RANGE,
    FAULT_STUCK_SENSOR,
    FAULT_NOISE
} FaultType;

/* Fault injection */
float fault_injection_apply(float sensor_value, FaultType fault);

/* Fault detection */
void fault_detection_init(void);
FaultType fault_detection_check(float sensor_value);

#endif
