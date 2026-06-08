#include "parser.h"

ParseStatus parse_frame(
    const uint8_t *frame,
    size_t frame_len,
    SensorMessage *out_msg
) {
    /*
     * TODO:
     * 1. Check null pointers.
     * 2. Check minimum frame length.
     * 3. Check frame header.
     * 4. Read payload length and message type.
     * 5. Check whether frame_len matches payload length.
     * 6. Calculate checksum.
     * 7. Parse temperature or IMU payload.
     * 8. Fill out_msg.
     */
    if (frame == NULL || out_msg == NULL) {
        return PARSE_ERR_NULL;
    }
    if (frame_len < 5) {
        return PARSE_ERR_LENGTH;
    }
    if (frame[0] != SENSOR_FRAME_HEADER_0 || frame[1] !=SENSOR_FRAME_HEADER_1) {
        return PARSE_ERR_HEADER;
    }
    size_t payload_len = frame[2];
    uint8_t type = frame[3];
    size_t expected_len = 5 + payload_len; // header(2) + length(1) + type(1) + payload + checksum(1)
    if (frame_len != expected_len) {
        return PARSE_ERR_LENGTH;
    }
    uint8_t checksum = 0;
    for (size_t i = 2; i < frame_len-1; i++) {
        checksum = (uint8_t)(checksum + frame[i]);
    }
    if (checksum != frame[frame_len - 1]) {
        return PARSE_ERR_CHECKSUM;
    }
    if (type == SENSOR_TYPE_TEMPERATURE) {
        if (payload_len != 2) {
            return PARSE_ERR_LENGTH;
        }
        int16_t temp = (int16_t)((uint16_t)frame[4] | ((uint16_t)frame[5] << 8));
        out_msg->type = type;
        out_msg->value_count = 1;
        out_msg->values[0] = temp;
        return PARSE_OK;
    } else if (type == SENSOR_TYPE_IMU) {
        if (payload_len != 6) {
            return PARSE_ERR_LENGTH;
        }
        out_msg->type = type;
        out_msg->value_count = 3;
        out_msg->values[0] = (int16_t)((uint16_t)frame[4] | ((uint16_t)frame[5] << 8));
        out_msg->values[1] = (int16_t)((uint16_t)frame[6] | ((uint16_t)frame[7] << 8));
        out_msg->values[2] = (int16_t)((uint16_t)frame[8] | ((uint16_t)frame[9] << 8));
        return PARSE_OK;
    }
    return PARSE_ERR_TYPE;
}

