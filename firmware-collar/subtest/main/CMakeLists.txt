# The tests use the collar firmware's own drivers (../../main), so a test that
# passes here means the normal cycle will work for that part.
set(COLLAR "../../main")
idf_component_register(
    SRCS "subtest.c"
         "${COLLAR}/capture.c" "${COLLAR}/accel.c" "${COLLAR}/gps.c" "${COLLAR}/analog.c"
         "${COLLAR}/data_format.c" "${COLLAR}/features.c" "${COLLAR}/lora.c" "${COLLAR}/wifi_upload.c"
    INCLUDE_DIRS "." "${COLLAR}")
