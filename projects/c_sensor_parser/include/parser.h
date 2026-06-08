#ifndef SENSOR_PARSER_H
#define SENSOR_PARSER_H

#include <stdint.h>
#include <stddef.h>

#define SENSOR_FRAME_HEADER_0 0xAA
#define SENSOR_FRAME_HEADER_1 0x55

#define SENSOR_TYPE_TEMPERATURE 0x01
#define SENSOR_TYPE_IMU 0x02

#define SENSOR_MAX_VALUES 3

typedef enum {
    PARSE_OK = 0,
    PARSE_ERR_NULL,
    PARSE_ERR_HEADER,
    PARSE_ERR_LENGTH,
    PARSE_ERR_CHECKSUM,
    PARSE_ERR_TYPE
} ParseStatus;

typedef struct {
    uint8_t type;
    int16_t values[SENSOR_MAX_VALUES];
    uint8_t value_count;
} SensorMessage;

ParseStatus parse_frame(
    const uint8_t *frame,
    size_t frame_len,
    SensorMessage *out_msg
);

#endif

