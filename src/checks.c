/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/* Compile-time checks that the library's values match Android's. Nothing here runs. */

#include "private.h"

/* Metadata */
_Static_assert((int)CAMERA2_TYPE_BYTE == (int)ACAMERA_TYPE_BYTE, "type");
_Static_assert((int)CAMERA2_TYPE_INT32 == (int)ACAMERA_TYPE_INT32, "type");
_Static_assert((int)CAMERA2_TYPE_FLOAT == (int)ACAMERA_TYPE_FLOAT, "type");
_Static_assert((int)CAMERA2_TYPE_INT64 == (int)ACAMERA_TYPE_INT64, "type");
_Static_assert((int)CAMERA2_TYPE_DOUBLE == (int)ACAMERA_TYPE_DOUBLE, "type");
_Static_assert((int)CAMERA2_TYPE_RATIONAL == (int)ACAMERA_TYPE_RATIONAL, "type");
_Static_assert(sizeof(camera2_rational_t) == sizeof(ACameraMetadata_rational), "rational");

/* Device */
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_IN_USE == (int)ERROR_CAMERA_IN_USE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_MAX_CAMERAS_IN_USE == (int)ERROR_MAX_CAMERAS_IN_USE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_DISABLED == (int)ERROR_CAMERA_DISABLED, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_DEVICE == (int)ERROR_CAMERA_DEVICE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_SERVICE == (int)ERROR_CAMERA_SERVICE, "device error");

/* Request */
_Static_assert((int)CAMERA2_TEMPLATE_PREVIEW == (int)TEMPLATE_PREVIEW, "template");
_Static_assert((int)CAMERA2_TEMPLATE_STILL_CAPTURE == (int)TEMPLATE_STILL_CAPTURE, "template");
_Static_assert((int)CAMERA2_TEMPLATE_RECORD == (int)TEMPLATE_RECORD, "template");
_Static_assert((int)CAMERA2_TEMPLATE_VIDEO_SNAPSHOT == (int)TEMPLATE_VIDEO_SNAPSHOT, "template");
_Static_assert((int)CAMERA2_TEMPLATE_ZERO_SHUTTER_LAG == (int)TEMPLATE_ZERO_SHUTTER_LAG, "template");
_Static_assert((int)CAMERA2_TEMPLATE_MANUAL == (int)TEMPLATE_MANUAL, "template");

/* Image formats */
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBA_8888 == (int)AIMAGE_FORMAT_RGBA_8888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBX_8888 == (int)AIMAGE_FORMAT_RGBX_8888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGB_888 == (int)AIMAGE_FORMAT_RGB_888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGB_565 == (int)AIMAGE_FORMAT_RGB_565, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBA_FP16 == (int)AIMAGE_FORMAT_RGBA_FP16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW16 == (int)AIMAGE_FORMAT_RAW16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_PRIVATE == (int)AIMAGE_FORMAT_PRIVATE, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_YUV_420_888 == (int)AIMAGE_FORMAT_YUV_420_888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW_PRIVATE == (int)AIMAGE_FORMAT_RAW_PRIVATE, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW10 == (int)AIMAGE_FORMAT_RAW10, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW12 == (int)AIMAGE_FORMAT_RAW12, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_JPEG == (int)AIMAGE_FORMAT_JPEG, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH_POINT_CLOUD == (int)AIMAGE_FORMAT_DEPTH_POINT_CLOUD, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_Y8 == (int)AIMAGE_FORMAT_Y8, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH16 == (int)AIMAGE_FORMAT_DEPTH16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_HEIC == (int)AIMAGE_FORMAT_HEIC, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH_JPEG == (int)AIMAGE_FORMAT_DEPTH_JPEG, "image format");
_Static_assert(sizeof(camera2_rect_t) == sizeof(AImageCropRect), "rect");

/* Hardware buffer formats */
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8A8_UNORM == (int)AHARDWAREBUFFER_FORMAT_R8G8B8A8_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8X8_UNORM == (int)AHARDWAREBUFFER_FORMAT_R8G8B8X8_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8_UNORM == (int)AHARDWAREBUFFER_FORMAT_R8G8B8_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R5G6B5_UNORM == (int)AHARDWAREBUFFER_FORMAT_R5G6B5_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R16G16B16A16_FLOAT == (int)AHARDWAREBUFFER_FORMAT_R16G16B16A16_FLOAT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R10G10B10A2_UNORM == (int)AHARDWAREBUFFER_FORMAT_R10G10B10A2_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_BLOB == (int)AHARDWAREBUFFER_FORMAT_BLOB, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_D16_UNORM == (int)AHARDWAREBUFFER_FORMAT_D16_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_D24_UNORM == (int)AHARDWAREBUFFER_FORMAT_D24_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_D24_UNORM_S8_UINT == (int)AHARDWAREBUFFER_FORMAT_D24_UNORM_S8_UINT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_D32_FLOAT == (int)AHARDWAREBUFFER_FORMAT_D32_FLOAT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_D32_FLOAT_S8_UINT == (int)AHARDWAREBUFFER_FORMAT_D32_FLOAT_S8_UINT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_S8_UINT == (int)AHARDWAREBUFFER_FORMAT_S8_UINT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_Y8Cb8Cr8_420 == (int)AHARDWAREBUFFER_FORMAT_Y8Cb8Cr8_420, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_YCbCr_P010 == (int)AHARDWAREBUFFER_FORMAT_YCbCr_P010, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R8_UNORM == (int)AHARDWAREBUFFER_FORMAT_R8_UNORM, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R16_UINT == (int)AHARDWAREBUFFER_FORMAT_R16_UINT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R16G16_UINT == (int)AHARDWAREBUFFER_FORMAT_R16G16_UINT, "hardware buffer format");
_Static_assert((int)CAMERA2_HARDWARE_BUFFER_FORMAT_R10G10B10A10_UNORM == (int)AHARDWAREBUFFER_FORMAT_R10G10B10A10_UNORM, "hardware buffer format");

/* Hardware buffer usage */
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_NEVER == AHARDWAREBUFFER_USAGE_CPU_READ_NEVER, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_RARELY == AHARDWAREBUFFER_USAGE_CPU_READ_RARELY, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_OFTEN == AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_MASK == AHARDWAREBUFFER_USAGE_CPU_READ_MASK, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_NEVER == AHARDWAREBUFFER_USAGE_CPU_WRITE_NEVER, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_RARELY == AHARDWAREBUFFER_USAGE_CPU_WRITE_RARELY, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_OFTEN == AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_MASK == AHARDWAREBUFFER_USAGE_CPU_WRITE_MASK, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_SAMPLED_IMAGE == AHARDWAREBUFFER_USAGE_GPU_SAMPLED_IMAGE, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_FRAMEBUFFER == AHARDWAREBUFFER_USAGE_GPU_FRAMEBUFFER, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_COLOR_OUTPUT == AHARDWAREBUFFER_USAGE_GPU_COLOR_OUTPUT, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_COMPOSER_OVERLAY == AHARDWAREBUFFER_USAGE_COMPOSER_OVERLAY, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_PROTECTED_CONTENT == AHARDWAREBUFFER_USAGE_PROTECTED_CONTENT, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VIDEO_ENCODE == AHARDWAREBUFFER_USAGE_VIDEO_ENCODE, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_SENSOR_DIRECT_DATA == AHARDWAREBUFFER_USAGE_SENSOR_DIRECT_DATA, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_DATA_BUFFER == AHARDWAREBUFFER_USAGE_GPU_DATA_BUFFER, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_CUBE_MAP == AHARDWAREBUFFER_USAGE_GPU_CUBE_MAP, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_GPU_MIPMAP_COMPLETE == AHARDWAREBUFFER_USAGE_GPU_MIPMAP_COMPLETE, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_FRONT_BUFFER == AHARDWAREBUFFER_USAGE_FRONT_BUFFER, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_0 == AHARDWAREBUFFER_USAGE_VENDOR_0, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_1 == AHARDWAREBUFFER_USAGE_VENDOR_1, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_2 == AHARDWAREBUFFER_USAGE_VENDOR_2, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_3 == AHARDWAREBUFFER_USAGE_VENDOR_3, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_4 == AHARDWAREBUFFER_USAGE_VENDOR_4, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_5 == AHARDWAREBUFFER_USAGE_VENDOR_5, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_6 == AHARDWAREBUFFER_USAGE_VENDOR_6, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_7 == AHARDWAREBUFFER_USAGE_VENDOR_7, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_8 == AHARDWAREBUFFER_USAGE_VENDOR_8, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_9 == AHARDWAREBUFFER_USAGE_VENDOR_9, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_10 == AHARDWAREBUFFER_USAGE_VENDOR_10, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_11 == AHARDWAREBUFFER_USAGE_VENDOR_11, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_12 == AHARDWAREBUFFER_USAGE_VENDOR_12, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_13 == AHARDWAREBUFFER_USAGE_VENDOR_13, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_14 == AHARDWAREBUFFER_USAGE_VENDOR_14, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_15 == AHARDWAREBUFFER_USAGE_VENDOR_15, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_16 == AHARDWAREBUFFER_USAGE_VENDOR_16, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_17 == AHARDWAREBUFFER_USAGE_VENDOR_17, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_18 == AHARDWAREBUFFER_USAGE_VENDOR_18, "hardware buffer usage");
_Static_assert(CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_19 == AHARDWAREBUFFER_USAGE_VENDOR_19, "hardware buffer usage");

/* Data spaces */
_Static_assert((int)CAMERA2_DATA_SPACE_UNKNOWN == (int)ADATASPACE_UNKNOWN, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_MASK == (int)ADATASPACE_STANDARD_MASK, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_UNSPECIFIED == (int)ADATASPACE_STANDARD_UNSPECIFIED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT709 == (int)ADATASPACE_STANDARD_BT709, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT601_625 == (int)ADATASPACE_STANDARD_BT601_625, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT601_625_UNADJUSTED == (int)ADATASPACE_STANDARD_BT601_625_UNADJUSTED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT601_525 == (int)ADATASPACE_STANDARD_BT601_525, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT601_525_UNADJUSTED == (int)ADATASPACE_STANDARD_BT601_525_UNADJUSTED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT2020 == (int)ADATASPACE_STANDARD_BT2020, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT2020_CONSTANT_LUMINANCE == (int)ADATASPACE_STANDARD_BT2020_CONSTANT_LUMINANCE, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_BT470M == (int)ADATASPACE_STANDARD_BT470M, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_FILM == (int)ADATASPACE_STANDARD_FILM, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_DCI_P3 == (int)ADATASPACE_STANDARD_DCI_P3, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_STANDARD_ADOBE_RGB == (int)ADATASPACE_STANDARD_ADOBE_RGB, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_MASK == (int)ADATASPACE_TRANSFER_MASK, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_UNSPECIFIED == (int)ADATASPACE_TRANSFER_UNSPECIFIED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_LINEAR == (int)ADATASPACE_TRANSFER_LINEAR, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_SRGB == (int)ADATASPACE_TRANSFER_SRGB, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M == (int)ADATASPACE_TRANSFER_SMPTE_170M, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_2 == (int)ADATASPACE_TRANSFER_GAMMA2_2, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_6 == (int)ADATASPACE_TRANSFER_GAMMA2_6, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_8 == (int)ADATASPACE_TRANSFER_GAMMA2_8, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_ST2084 == (int)ADATASPACE_TRANSFER_ST2084, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_TRANSFER_HLG == (int)ADATASPACE_TRANSFER_HLG, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_RANGE_MASK == (int)ADATASPACE_RANGE_MASK, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_RANGE_UNSPECIFIED == (int)ADATASPACE_RANGE_UNSPECIFIED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_RANGE_FULL == (int)ADATASPACE_RANGE_FULL, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_RANGE_LIMITED == (int)ADATASPACE_RANGE_LIMITED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_RANGE_EXTENDED == (int)ADATASPACE_RANGE_EXTENDED, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_SCRGB_LINEAR == (int)ADATASPACE_SCRGB_LINEAR, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_SRGB == (int)ADATASPACE_SRGB, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_SCRGB == (int)ADATASPACE_SCRGB, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_DISPLAY_P3 == (int)ADATASPACE_DISPLAY_P3, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT2020_PQ == (int)ADATASPACE_BT2020_PQ, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT2020_ITU_PQ == (int)ADATASPACE_BT2020_ITU_PQ, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_ADOBE_RGB == (int)ADATASPACE_ADOBE_RGB, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_JFIF == (int)ADATASPACE_JFIF, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT601_625 == (int)ADATASPACE_BT601_625, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT601_525 == (int)ADATASPACE_BT601_525, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT2020 == (int)ADATASPACE_BT2020, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT709 == (int)ADATASPACE_BT709, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_DCI_P3 == (int)ADATASPACE_DCI_P3, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_SRGB_LINEAR == (int)ADATASPACE_SRGB_LINEAR, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT2020_HLG == (int)ADATASPACE_BT2020_HLG, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_BT2020_ITU_HLG == (int)ADATASPACE_BT2020_ITU_HLG, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_DEPTH == (int)ADATASPACE_DEPTH, "data space");
_Static_assert((int)CAMERA2_DATA_SPACE_DYNAMIC_DEPTH == (int)ADATASPACE_DYNAMIC_DEPTH, "data space");

/* Session */
_Static_assert((int)CAMERA2_CAPTURE_FAILURE_REASON_FLUSHED == (int)CAPTURE_FAILURE_REASON_FLUSHED, "failure reason");
_Static_assert((int)CAMERA2_CAPTURE_FAILURE_REASON_ERROR == (int)CAPTURE_FAILURE_REASON_ERROR, "failure reason");
_Static_assert(CAMERA2_CAPTURE_SEQUENCE_ID_NONE == CAPTURE_SEQUENCE_ID_NONE, "sequence id");

/* Encoder */
_Static_assert((int)CAMERA2_CODEC_CONFIGURE_FLAG_ENCODE == (int)AMEDIACODEC_CONFIGURE_FLAG_ENCODE, "configure flag");
_Static_assert((int)CAMERA2_CODEC_BUFFER_FLAG_KEY_FRAME == (int)AMEDIACODEC_BUFFER_FLAG_KEY_FRAME, "buffer flag");
_Static_assert((int)CAMERA2_CODEC_BUFFER_FLAG_CODEC_CONFIG == (int)AMEDIACODEC_BUFFER_FLAG_CODEC_CONFIG, "buffer flag");
_Static_assert((int)CAMERA2_CODEC_BUFFER_FLAG_END_OF_STREAM == (int)AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM, "buffer flag");
_Static_assert((int)CAMERA2_CODEC_BUFFER_FLAG_PARTIAL_FRAME == (int)AMEDIACODEC_BUFFER_FLAG_PARTIAL_FRAME, "buffer flag");
_Static_assert((int)CAMERA2_CODEC_INFO_TRY_AGAIN_LATER == (int)AMEDIACODEC_INFO_TRY_AGAIN_LATER, "codec info");
_Static_assert((int)CAMERA2_CODEC_INFO_OUTPUT_FORMAT_CHANGED == (int)AMEDIACODEC_INFO_OUTPUT_FORMAT_CHANGED, "codec info");
_Static_assert((int)CAMERA2_CODEC_INFO_OUTPUT_BUFFERS_CHANGED == (int)AMEDIACODEC_INFO_OUTPUT_BUFFERS_CHANGED, "codec info");

/* Muxer */
_Static_assert((int)CAMERA2_MUXER_OUTPUT_FORMAT_MPEG_4 == (int)AMEDIAMUXER_OUTPUT_FORMAT_MPEG_4, "muxer format");
_Static_assert((int)CAMERA2_MUXER_OUTPUT_FORMAT_WEBM == (int)AMEDIAMUXER_OUTPUT_FORMAT_WEBM, "muxer format");
_Static_assert((int)CAMERA2_MUXER_OUTPUT_FORMAT_THREE_GPP == (int)AMEDIAMUXER_OUTPUT_FORMAT_THREE_GPP, "muxer format");
