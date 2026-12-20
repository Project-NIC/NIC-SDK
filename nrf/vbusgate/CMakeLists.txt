# NIC-SDK — a Zephyr module built into MCUboot alone: the VBUS gate (NRF.md).
if(CONFIG_VBUS_GATE)
  zephyr_library()
  zephyr_library_sources(vbusgate.c)
endif()
