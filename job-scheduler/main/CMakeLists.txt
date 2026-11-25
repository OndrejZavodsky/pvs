idf_component_register(
    SRCS
        "main.cpp"
        "console.cpp"
        "job_table.cpp"
        "worker.cpp"
        "command_parser.cpp"
        "supervisor.cpp"
    INCLUDE_DIRS "."
    PRIV_REQUIRES
        freertos                    
        esp_driver_gpio            
        esp_driver_usb_serial_jtag
        esp_timer                
        esp_hw_support          
        mbedtls                
)
	INCLUDE_DIRS ".")
