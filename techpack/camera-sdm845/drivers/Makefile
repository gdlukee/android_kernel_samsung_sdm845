obj-$(CONFIG_SPECTRA_CAMERA) += cam_req_mgr/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_utils/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_core/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_sync/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_smmu/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_cpas/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_cdm/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_isp/
ifneq ($(filter y,$(CONFIG_SEC_LYKANLTE_PROJECT) $(CONFIG_SEC_STARQLTE_PROJECT) $(CONFIG_SEC_STAR2QLTE_PROJECT) $(CONFIG_SEC_CROWNQLTE_PROJECT)),)
obj-$(CONFIG_SPECTRA_CAMERA) += cam_sensor_module_samsung/
else
obj-$(CONFIG_SPECTRA_CAMERA) += cam_sensor_module/
endif
obj-$(CONFIG_SPECTRA_CAMERA) += cam_icp/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_jpeg/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_fd/
obj-$(CONFIG_SPECTRA_CAMERA) += cam_lrme/
