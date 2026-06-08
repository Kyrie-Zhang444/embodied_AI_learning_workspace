# Test Cases

先手工设计测试数据，再运行程序验证。

| Case | Input | Expected | Actual | Pass |
|---|---|---|---|---|
| null pointer | `NULL, 0` | `PARSE_ERR_NULL` | `PARSE_ERR_NULL` | Yes |
| valid temperature | `AA 55 02 01 C4 09 D0` | `PARSE_OK`, value `2500` | `PARSE_OK`, value `2500` | Yes |
| valid imu | `AA 55 06 02 01 00 02 00 03 00 0E` | `PARSE_OK`, values `[1, 2, 3]` | `PARSE_OK`, values `[1, 2, 3]` | Yes |
| bad header | `00 00 02 01 C4 09 D0` | `PARSE_ERR_HEADER` | `PARSE_ERR_HEADER` | Yes |
| bad length | `AA 55 03 01 C4 09 D0` | `PARSE_ERR_LENGTH` | `PARSE_ERR_LENGTH` | Yes |
| bad checksum | `AA 55 02 01 C4 09 00` | `PARSE_ERR_CHECKSUM` | `PARSE_ERR_CHECKSUM` | Yes |
| unknown type | `AA 55 00 99 99` | `PARSE_ERR_TYPE` | `PARSE_ERR_TYPE` | Yes |
