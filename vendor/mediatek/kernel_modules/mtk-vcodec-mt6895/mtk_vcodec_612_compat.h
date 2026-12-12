/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _MTK_VCODEC_612_COMPAT_H_
#define _MTK_VCODEC_612_COMPAT_H_

#include <linux/version.h>
#include <linux/vmalloc.h>
#include <linux/string.h>
#include <linux/pm_runtime.h>
#include <soc/mediatek/smi-vendor.h>
#include "mtk-v4l2-controls.h"

#ifndef strlcpy
#define strlcpy strscpy
#endif

#ifndef V4L2_CTRL_CLASS_MPEG
#define V4L2_CTRL_CLASS_MPEG V4L2_CTRL_CLASS_CODEC
#endif

/* 6.12 SMI larb power control uses pm_runtime */
static inline int mtk_smi_larb_get(struct device *larbdev)
{
	return pm_runtime_resume_and_get(larbdev);
}

static inline void mtk_smi_larb_put(struct device *larbdev)
{
	pm_runtime_put_sync(larbdev);
}

/* Include 6.12 VCP headers BEFORE remapping legacy names to *_ex wrappers */
#include "vcp_status.h"
#include "vcp_helper.h"

#ifndef VCP_IOMMU_256MB1
#define VCP_IOMMU_256MB1 VCP_IOMMU_VCP
#endif
#ifndef VCP_IOMMU_VDEC_512MB1
#define VCP_IOMMU_VDEC_512MB1 VCP_IOMMU_VDEC
#endif
#ifndef VCP_IOMMU_VENC_512MB2
#define VCP_IOMMU_VENC_512MB2 VCP_IOMMU_VENC
#endif
#ifndef VCP_IOMMU_WORK_256MB2
#define VCP_IOMMU_WORK_256MB2 VCP_IOMMU_WORK
#endif

#define vcp_get_reserve_mem_phys(id) vcp_get_reserve_mem_phys_ex(id)
#define vcp_get_reserve_mem_virt(id) vcp_get_reserve_mem_virt_ex(id)
#define vcp_get_reserve_mem_size(id) vcp_get_reserve_mem_size_ex(id)
#define vcp_register_feature(id) vcp_register_feature_ex(id)
#define vcp_deregister_feature(id) vcp_deregister_feature_ex(id)
#define is_vcp_ready(id) is_vcp_ready_ex((enum feature_id)(id))
#define vcp_get_io_device(id) vcp_get_io_device_ex(id)
#define get_vcp_generation() vcp_cmd_ex(VDEC_FEATURE_ID, VCP_GET_GEN, "vcodec")
#define trigger_vcp_halt(id) vcp_cmd_ex(VDEC_FEATURE_ID, VCP_SET_HALT, "vcodec")

#endif
