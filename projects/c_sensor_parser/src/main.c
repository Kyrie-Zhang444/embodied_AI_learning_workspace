#include <stdio.h>
#include "parser.h"

static const char *status_to_string(ParseStatus status) {
    switch (status) {
        case PARSE_OK:
            return "PARSE_OK";
        case PARSE_ERR_NULL:
            return "PARSE_ERR_NULL";
        case PARSE_ERR_HEADER:
            return "PARSE_ERR_HEADER";
        case PARSE_ERR_LENGTH:
            return "PARSE_ERR_LENGTH";
        case PARSE_ERR_CHECKSUM:
            return "PARSE_ERR_CHECKSUM";
        case PARSE_ERR_TYPE:
            return "PARSE_ERR_TYPE";
        default:
            return "PARSE_UNKNOWN";
    }
}

static void run_case(const char *name, const uint8_t *frame, size_t frame_len) {
    SensorMessage msg = {0};
    ParseStatus status = parse_frame(frame, frame_len, &msg);
    printf("[%s] status = %s\n", name, status_to_string(status));
    if (status == PARSE_OK) {
        printf("  type = %u, value_count = %u, values = [", msg.type, msg.value_count);
        for (uint8_t i = 0; i < msg.value_count; ++i) {
            if (i > 0) {
                printf(", ");
            }
            printf("%d", msg.values[i]);
        }
        printf("]\n");
    }
}

static const uint8_t valid_temp_frame[] = {
    SENSOR_FRAME_HEADER_0, SENSOR_FRAME_HEADER_1, // header
    2, // payload length
    SENSOR_TYPE_TEMPERATURE, // type
    0xC4, 0x09, // 
    0xD0 // 
};
static const uint8_t valid_imu_frame[] = {
    SENSOR_FRAME_HEADER_0, SENSOR_FRAME_HEADER_1, // header
    6, // payload length
    SENSOR_TYPE_IMU, // type
    0x01, 0x00, // x
    0x02, 0x00, // y
    0x03, 0x00, // z
    0x0E // checksum
};
static const uint8_t bad_header_frame[] = {
    0x00, 0x00, // bad header
    2, // payload length
    SENSOR_TYPE_TEMPERATURE, // type
    0xC4, 0x09, // 
    0xD0 // checksum
};
static const uint8_t bad_length_frame[] = {
    SENSOR_FRAME_HEADER_0, SENSOR_FRAME_HEADER_1, // header
    3, // payload length
    SENSOR_TYPE_TEMPERATURE, // type
    0xC4, 0x09, // 
    0xD0 // 
};
static const uint8_t bad_checksum_temp_frame[] = {
    SENSOR_FRAME_HEADER_0, SENSOR_FRAME_HEADER_1, // header
    2, // payload length
    SENSOR_TYPE_TEMPERATURE, // type
    0xC4, 0x09, // 
    0x00 // bad checksum
};
static const uint8_t unknown_type_frame[] = {
    0xAA, 0x55, 0x00, 0x99, 0x99
};


int main(void) {
    run_case("Null Pointer", NULL, 0);
    run_case("Valid Temperature Frame", valid_temp_frame, sizeof(valid_temp_frame));
    run_case("Valid IMU Frame", valid_imu_frame, sizeof(valid_imu_frame));
    run_case("Bad Header Frame", bad_header_frame, sizeof(bad_header_frame));
    run_case("Bad Length Frame", bad_length_frame, sizeof(bad_length_frame));
    run_case("Bad Checksum Frame", bad_checksum_temp_frame, sizeof(bad_checksum_temp_frame));
    run_case("Unknown Type Frame", unknown_type_frame, sizeof(unknown_type_frame));

    return 0;
}
