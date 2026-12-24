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

ifeq ($(CONFIG_SEC_STARQLTE_PROJECT), y)
include $(srctree)/techpack/camera-sdm845/config/starqltecamera.conf
LINUXINCLUDE    += \
		-include $(srctree)/techpack/camera-sdm845/config/starqltecameraconf.h
endif

ifeq ($(CONFIG_SEC_STAR2QLTE_PROJECT), y)
include $(srctree)/techpack/camera-sdm845/config/star2qltecamera.conf
LINUXINCLUDE    += \
		-include $(srctree)/techpack/camera-sdm845/config/star2qltecameraconf.h
endif

ifeq ($(CONFIG_SEC_CROWNQLTE_PROJECT), y)
include $(srctree)/techpack/camera-sdm845/config/crownqltecamera.conf
LINUXINCLUDE    += \
		-include $(srctree)/techpack/camera-sdm845/config/crownqltecameraconf.h
endif

ifdef CONFIG_SPECTRA_CAMERA_SDM845
# Use USERINCLUDE when you must reference the UAPI directories only.
USERINCLUDE     += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi

# Use LINUXINCLUDE when you must reference the include/ directory.
# Needed to be compatible with the O= option
ifneq ($(filter y,$(CONFIG_SEC_LYKANLTE_PROJECT) $(CONFIG_SEC_STARQLTE_PROJECT) $(CONFIG_SEC_STAR2QLTE_PROJECT) $(CONFIG_SEC_CROWNQLTE_PROJECT)),)
# Samsung's camera HAL uses a different cam_sensor.h ABI
LINUXINCLUDE    += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi/samsung
endif

LINUXINCLUDE    += \
                -I$(srctree)/techpack/camera-sdm845/include/uapi \
                -I$(srctree)/techpack/camera-sdm845/include
obj-y += drivers/
endif
