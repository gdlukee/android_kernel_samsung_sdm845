# SPDX-License-Identifier: GPL-2.0-only

# auto-detect subdirs
ifeq ($(CONFIG_ARCH_SDM845), y)
include $(srctree)/techpack/camera-sdm845/config/sdm845camera.conf
endif

ifeq ($(CONFIG_ARCH_SDM845), y)
LINUXINCLUDE    += \
		-include $(srctree)/techpack/camera-sdm845/config/sdm845cameraconf.h
endif

ifeq ($(CONFIG_SEC_LYKANLTE_PROJECT), y)
include $(srctree)/techpack/camera-sdm845/config/lykanltecamera.conf
LINUXINCLUDE    += \
		-include $(srctree)/techpack/camera-sdm845/config/lykanltecameraconf.h
endif

ifdef CONFIG_SPECTRA_CAMERA_SDM845
# Use USERINCLUDE when you must reference the UAPI directories only.
USERINCLUDE     += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi

# Use LINUXINCLUDE when you must reference the include/ directory.
# Needed to be compatible with the O= option
ifeq ($(CONFIG_SEC_LYKANLTE_PROJECT),y)
# Samsung's camera HAL uses a different cam_sensor.h ABI
LINUXINCLUDE    += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi/samsung
endif

LINUXINCLUDE    += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi \
                -I$(srctree)/techpack/camera-sdm845/include
obj-y += drivers/
endif
