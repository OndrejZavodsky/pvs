idf_component_register(
SRCS "main.cpp" "Button.cpp"
INCLUDE_DIRS "."
PRIV_REQUIRES esp_driver_gpio freertos log
)
