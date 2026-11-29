idf_component_register(
    SRCS "main.cpp" "ap_list.cpp" "terminal.cpp" "button.cpp"
    INCLUDE_DIRS "."
    PRIV_REQUIRES
        freertos
        esp_driver_gpio
        esp_driver_usb_serial_jtag
        esp_wifi
        esp_netif
        esp_event
        nvs_flash
)
