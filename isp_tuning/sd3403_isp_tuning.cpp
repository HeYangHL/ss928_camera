#include "sd3403_isp_tuning.hpp"

static uint16_t isp_value_clamp(uint16_t v, uint16_t max)
{
    return v > max ? max : v;
}

static uint16_t isp_value_scale(uint16_t v, uint16_t max)
{
    v = isp_value_clamp(v, 100);
    return (uint16_t)((uint32_t)v * max / 100);
}

static uint16_t isp_value_unscale(uint16_t v, uint16_t max)
{
    v = isp_value_clamp(v, max);
    return (uint16_t)((uint32_t)v * 100 / max);
}

int SD3403_ISP_TUNING::brightness_set(uint8_t pipe, uint16_t v)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc brightness error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.luma = v;
    ret = hi_mpi_isp_set_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set isp csc brightness error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}
uint16_t SD3403_ISP_TUNING::brightness_get(uint8_t pipe)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc brightness error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }

    return attr.luma;
}

int SD3403_ISP_TUNING::contrast_set(uint8_t pipe, uint16_t v)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc contrast error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.contr = v;
    ret = hi_mpi_isp_set_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set isp csc contrast error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}
uint16_t SD3403_ISP_TUNING::contrast_get(uint8_t pipe)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc contrast error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }

    return attr.contr;
}

int SD3403_ISP_TUNING::hue_set(uint8_t pipe, uint16_t v)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc hue error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.hue = v;
    ret = hi_mpi_isp_set_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set isp csc hue error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}
uint16_t SD3403_ISP_TUNING::hue_get(uint8_t pipe)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc hue error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }

    return attr.hue;
}

int SD3403_ISP_TUNING::power_line_frequency_set(uint8_t pipe, uint8_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret = 0;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if (ret != HI_SUCCESS) {
        ss_print("[%s %d] get antiflicker err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    switch(v){
        case 0:
            attr.auto_attr.antiflicker.enable = HI_FALSE;
            break;
        case 1:
            attr.auto_attr.antiflicker.enable = HI_TRUE;
            attr.auto_attr.antiflicker.frequency = 50;
            break;
        case 2:
            attr.auto_attr.antiflicker.enable = HI_TRUE;
            attr.auto_attr.antiflicker.frequency = 60;
            break;
        default:
            break;
    }
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if (ret != HI_SUCCESS) {
        ss_print("[%s %d] set antiflicker err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::power_line_frequency_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret = 0;
    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if (ret != HI_SUCCESS) {
        ss_print("[%s %d] get antiflicker err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    if((!attr.auto_attr.antiflicker.enable) || (attr.auto_attr.antiflicker.frequency != 50 &&  attr.auto_attr.antiflicker.frequency != 60))
        return 0;
    return ((attr.auto_attr.antiflicker.frequency == 50) ? 0x1 : 0x2);
}

int SD3403_ISP_TUNING::saturation_set(uint8_t pipe, uint16_t v)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc saturation error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.satu = v;
    ret = hi_mpi_isp_set_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set isp csc saturation error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::saturation_get(uint8_t pipe)
{
    hi_isp_csc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_csc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp csc saturation error code : 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.satu;
}

int SD3403_ISP_TUNING::sharpness_set(uint8_t pipe, uint16_t v)
{
    hi_isp_sharpen_attr attr;
    hi_s32 ret;
    hi_u32 i;
    hi_u16 texture_strength;
    hi_u16 edge_strength;

    ret = hi_mpi_isp_get_sharpen_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get sharpen err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    texture_strength = isp_value_scale(v, 4095);
    edge_strength = isp_value_scale(v, 4095);
    attr.en = (v == 0) ? HI_FALSE : HI_TRUE;
    attr.op_type = HI_OP_MODE_MANUAL;
    for(i = 0; i < OT_ISP_SHARPEN_GAIN_NUM; i++)
    {
        attr.manual_attr.texture_strength[i] = texture_strength;
        attr.manual_attr.edge_strength[i] = edge_strength;
    }
    attr.manual_attr.g_gain = isp_value_scale(v, 255);
    attr.manual_attr.max_sharp_gain = isp_value_scale(v, 0x7ff);
    ret = hi_mpi_isp_set_sharpen_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set sharpen err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::sharpness_get(uint8_t pipe)
{
    hi_isp_sharpen_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_sharpen_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get sharpen err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    if(attr.en == HI_FALSE)
    {
        return 0;
    }
    return isp_value_unscale(attr.manual_attr.texture_strength[0], 4095);
}

int SD3403_ISP_TUNING::ae_bypass_set(uint8_t pipe, uint8_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ae bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.bypass = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set ae bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::ae_bypass_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ae bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.bypass ? 1 : 0;
}

int SD3403_ISP_TUNING::ae_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ae mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set ae mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::ae_mode_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ae mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::exposure_time_set(uint8_t pipe, uint32_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get exposure time err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.exp_time_op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.exp_time = v;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set exposure time err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint32_t SD3403_ISP_TUNING::exposure_time_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get exposure time err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.exp_time;
}

int SD3403_ISP_TUNING::a_gain_set(uint8_t pipe, uint32_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get a_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.a_gain_op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.a_gain = v;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set a_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint32_t SD3403_ISP_TUNING::a_gain_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get a_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.a_gain;
}

int SD3403_ISP_TUNING::d_gain_set(uint8_t pipe, uint32_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.d_gain_op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.d_gain = v;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint32_t SD3403_ISP_TUNING::d_gain_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.d_gain;
}

int SD3403_ISP_TUNING::isp_d_gain_set(uint8_t pipe, uint32_t v)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp_d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.ispd_gain_op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.isp_d_gain = v;
    ret = hi_mpi_isp_set_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set isp_d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint32_t SD3403_ISP_TUNING::isp_d_gain_get(uint8_t pipe)
{
    hi_isp_exposure_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_exposure_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get isp_d_gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.isp_d_gain;
}

int SD3403_ISP_TUNING::awb_bypass_set(uint8_t pipe, uint8_t v)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.bypass = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set wb bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::awb_bypass_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb bypass err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.bypass ? 1 : 0;
}

int SD3403_ISP_TUNING::awb_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set wb mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::awb_mode_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::awb_temp_set(uint8_t pipe, uint16_t v)
{
    hi_isp_wb_attr attr;
    hi_u16 awb_gain[4];
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb temp err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    ret = hi_mpi_isp_cal_gain_by_temp(pipe, &attr, v, 0, awb_gain);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] cal wb gain by temp err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.r_gain = awb_gain[0];
    attr.manual_attr.gr_gain = awb_gain[1];
    attr.manual_attr.gb_gain = awb_gain[2];
    attr.manual_attr.b_gain = awb_gain[3];
    ret = hi_mpi_isp_set_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set wb temp err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::awb_temp_get(uint8_t pipe)
{
    hi_isp_wb_info info;
    hi_s32 ret;

    ret = hi_mpi_isp_query_wb_info(pipe, &info);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] query wb temp err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return info.color_temp;
}

int SD3403_ISP_TUNING::awb_gain_set(uint8_t pipe, uint16_t r_gain, uint16_t gr_gain, uint16_t gb_gain, uint16_t b_gain)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.r_gain = r_gain;
    attr.manual_attr.gr_gain = gr_gain;
    attr.manual_attr.gb_gain = gb_gain;
    attr.manual_attr.b_gain = b_gain;
    ret = hi_mpi_isp_set_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set wb gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::awb_r_gain_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb r gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.r_gain;
}

uint16_t SD3403_ISP_TUNING::awb_gr_gain_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb gr gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.gr_gain;
}

uint16_t SD3403_ISP_TUNING::awb_gb_gain_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb gb gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.gb_gain;
}

uint16_t SD3403_ISP_TUNING::awb_b_gain_get(uint8_t pipe)
{
    hi_isp_wb_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_wb_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get wb b gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.manual_attr.b_gain;
}

int SD3403_ISP_TUNING::color_tone_set(uint8_t pipe, uint16_t r, uint16_t g, uint16_t b)
{
    hi_isp_color_tone_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_color_tone_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get color tone err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.red_cast_gain = 0x100 + isp_value_scale(r, 0x80);
    attr.green_cast_gain = 0x100 + isp_value_scale(g, 0x80);
    attr.blue_cast_gain = 0x100 + isp_value_scale(b, 0x80);
    ret = hi_mpi_isp_set_color_tone_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set color tone err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::color_tone_r_get(uint8_t pipe)
{
    hi_isp_color_tone_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_color_tone_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get color tone r err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.red_cast_gain - 0x100, 0x80);
}

uint16_t SD3403_ISP_TUNING::color_tone_g_get(uint8_t pipe)
{
    hi_isp_color_tone_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_color_tone_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get color tone g err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.green_cast_gain - 0x100, 0x80);
}

uint16_t SD3403_ISP_TUNING::color_tone_b_get(uint8_t pipe)
{
    hi_isp_color_tone_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_color_tone_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get color tone b err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.blue_cast_gain - 0x100, 0x80);
}

int SD3403_ISP_TUNING::gamma_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_gamma_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get gamma enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.enable = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set gamma enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::gamma_enable_get(uint8_t pipe)
{
    hi_isp_gamma_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get gamma enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.enable ? 1 : 0;
}

int SD3403_ISP_TUNING::gamma_curve_set(uint8_t pipe, uint16_t v)
{
    hi_isp_gamma_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get gamma curve err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.curve_type = (hi_isp_gamma_curve_type)v;
    ret = hi_mpi_isp_set_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set gamma curve err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::gamma_curve_get(uint8_t pipe)
{
    hi_isp_gamma_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_gamma_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get gamma curve err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (uint16_t)attr.curve_type;
}

int SD3403_ISP_TUNING::dehaze_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.en = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set dehaze enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::dehaze_enable_get(uint8_t pipe)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.en ? 1 : 0;
}

int SD3403_ISP_TUNING::dehaze_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set dehaze mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::dehaze_mode_get(uint8_t pipe)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::dehaze_strength_set(uint8_t pipe, uint16_t v)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.strength = isp_value_scale(v, 0xff);
    ret = hi_mpi_isp_set_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set dehaze strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::dehaze_strength_get(uint8_t pipe)
{
    hi_isp_dehaze_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_dehaze_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get dehaze strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.manual_attr.strength, 0xff);
}

int SD3403_ISP_TUNING::drc_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.enable = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set drc enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::drc_enable_get(uint8_t pipe)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.enable ? 1 : 0;
}

int SD3403_ISP_TUNING::drc_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set drc mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::drc_mode_get(uint8_t pipe)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::drc_strength_set(uint8_t pipe, uint16_t v)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.strength = isp_value_scale(v, 0x3ff);
    ret = hi_mpi_isp_set_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set drc strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::drc_strength_get(uint8_t pipe)
{
    hi_isp_drc_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_drc_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get drc strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.manual_attr.strength, 0x3ff);
}

int SD3403_ISP_TUNING::nr_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.en = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set nr enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::nr_enable_get(uint8_t pipe)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.en ? 1 : 0;
}

int SD3403_ISP_TUNING::nr_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set nr mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::nr_mode_get(uint8_t pipe)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::nr_strength_set(uint8_t pipe, uint16_t v)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.tnr_en = HI_TRUE;
    attr.tnr_cfg.tnr_manual.tfs = isp_value_scale(v, 0xff);
    ret = hi_mpi_isp_set_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set nr strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::nr_strength_get(uint8_t pipe)
{
    hi_isp_nr_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_nr_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get nr strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.tnr_cfg.tnr_manual.tfs, 0xff);
}

int SD3403_ISP_TUNING::clut_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.en = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set clut enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::clut_enable_get(uint8_t pipe)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.en ? 1 : 0;
}

int SD3403_ISP_TUNING::clut_gain_set(uint8_t pipe, uint16_t r, uint16_t g, uint16_t b)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.gain_r = isp_value_scale(r, 4095);
    attr.gain_g = isp_value_scale(g, 4095);
    attr.gain_b = isp_value_scale(b, 4095);
    ret = hi_mpi_isp_set_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set clut gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::clut_r_gain_get(uint8_t pipe)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut r gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.gain_r, 4095);
}

uint16_t SD3403_ISP_TUNING::clut_g_gain_get(uint8_t pipe)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut g gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.gain_g, 4095);
}

uint16_t SD3403_ISP_TUNING::clut_b_gain_get(uint8_t pipe)
{
    hi_isp_clut_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_clut_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get clut b gain err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.gain_b, 4095);
}

int SD3403_ISP_TUNING::bayershp_enable_set(uint8_t pipe, uint8_t v)
{
    hi_isp_bayershp_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get bayershp enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.en = v ? HI_TRUE : HI_FALSE;
    ret = hi_mpi_isp_set_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set bayershp enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::bayershp_enable_get(uint8_t pipe)
{
    hi_isp_bayershp_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get bayershp enable err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return attr.en ? 1 : 0;
}

int SD3403_ISP_TUNING::bayershp_strength_set(uint8_t pipe, uint16_t v)
{
    hi_isp_bayershp_attr attr;
    hi_s32 ret;
    hi_u32 i;
    hi_u16 strength;

    ret = hi_mpi_isp_get_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get bayershp strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    strength = isp_value_scale(v, 1023);
    attr.op_type = HI_OP_MODE_MANUAL;
    for(i = 0; i < OT_ISP_BSHP_HALF_CURVE_NUM; i++)
    {
        attr.manual_attr.edge_hf_strength[i] = strength;
        attr.manual_attr.texture_hf_strength[i] = strength;
    }
    attr.manual_attr.texture_max_gain = strength;
    attr.manual_attr.edge_max_gain = strength;
    attr.manual_attr.g_chn_gain = isp_value_scale(v, 127);
    ret = hi_mpi_isp_set_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set bayershp strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::bayershp_strength_get(uint8_t pipe)
{
    hi_isp_bayershp_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_bayershp_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get bayershp strength err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.manual_attr.texture_max_gain, 1023);
}

int SD3403_ISP_TUNING::ccm_saturation_mode_set(uint8_t pipe, uint8_t v)
{
    hi_isp_saturation_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ccm saturation mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = v ? HI_OP_MODE_MANUAL : HI_OP_MODE_AUTO;
    ret = hi_mpi_isp_set_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set ccm saturation mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint8_t SD3403_ISP_TUNING::ccm_saturation_mode_get(uint8_t pipe)
{
    hi_isp_saturation_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ccm saturation mode err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return (attr.op_type == HI_OP_MODE_MANUAL) ? 1 : 0;
}

int SD3403_ISP_TUNING::ccm_saturation_set(uint8_t pipe, uint16_t v)
{
    hi_isp_saturation_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ccm saturation err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    attr.op_type = HI_OP_MODE_MANUAL;
    attr.manual_attr.saturation = isp_value_scale(v, 0xff);
    ret = hi_mpi_isp_set_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] set ccm saturation err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return 0;
}

uint16_t SD3403_ISP_TUNING::ccm_saturation_get(uint8_t pipe)
{
    hi_isp_saturation_attr attr;
    hi_s32 ret;

    ret = hi_mpi_isp_get_saturation_attr(pipe, &attr);
    if(ret != HI_SUCCESS)
    {
        ss_print("[%s %d] get ccm saturation err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    return isp_value_unscale(attr.manual_attr.saturation, 0xff);
}

//获取光照强度，用于切换ircut
int SD3403_ISP_TUNING::get_isp_average_brightness(int vi_pipe, unsigned char *brightness)
{
    hi_isp_exp_info exp_info;
    hi_s32 ret;

    if (brightness == NULL) {
        return -1;
    }

    // 查询AE内部状态信息
    ret = hi_mpi_isp_query_exposure_info(vi_pipe, &exp_info);
    if (ret != 0) {
        ss_print("[%s %d] get ccm saturation err 0x%x\n", __func__, __LINE__, ret);
        return ret;
    }

    // exp_info.ave_lum 即为平均亮度值
    *brightness = exp_info.ave_lum;

    return 0;
}
// 获取 EV 指数（值越大，环境越暗）
int SD3403_ISP_TUNING::get_ev_index(int vi_pipe, unsigned long long *ev_index)
{
    hi_isp_exp_info exp_info;
    hi_s32 ret = 0;

    ret = hi_mpi_isp_query_exposure_info(vi_pipe, &exp_info);
    if (ret != HI_SUCCESS) {
        ss_print("[%s %d] get hi_mpi_isp_query_exposure_info err 0x%x\n", __func__, __LINE__, ret);
        return -1;
    }
    *ev_index = (unsigned long long)exp_info.exp_time 
              * exp_info.a_gain 
              * exp_info.d_gain 
              * exp_info.isp_d_gain;
    return 0;
}

// 获取 AWB 全局 RGB 分量
int SD3403_ISP_TUNING::get_awb_rgb(int vi_pipe, unsigned short *r, unsigned short *g, unsigned short *b)
{
    hi_isp_wb_stats wb_stats;
    hi_s32 ret;

    // 调用正确的统计信息获取接口
    ret = hi_mpi_isp_get_wb_stats(vi_pipe, &wb_stats);
    if (ret != 0) {
        return -1;
    }

    // 从 wb_stats 中直接读取全局统计的 RGB 均值
    *r = wb_stats.global_r;
    *g = wb_stats.global_g;
    *b = wb_stats.global_b;

    return 0;
}

int SD3403_ISP_TUNING::check_switch_to_day(int vi_pipe)
{
    unsigned long long ev;
    unsigned short r, g, b;

    if (get_ev_index(vi_pipe, &ev) != 0 || get_awb_rgb(vi_pipe, &r, &g, &b) != 0) {
        return 0; // 数据获取失败，保持当前状态
    }

    // 条件 1：EV 值显示环境已变亮
    if (ev > EV_THRESHOLD_NIGHT_TO_DAY) {
        return 0; // 还不够亮，继续夜间模式
    }

    // 条件 2：AWB RGB 分量表明红外光占比很小（排除红外反光）
    if (g == 0) return 0; // 防止除零
    float r_ratio = (float)r / (float)g;
    float b_ratio = (float)b / (float)g;

    // 如果 R 或 B 相对 G 的比值过大，说明画面可能被红外光主导，不应切回彩色
    if (r_ratio > IR_RATIO_THRESHOLD || b_ratio > IR_RATIO_THRESHOLD) {
        return 0; // 红外反光明显，保持夜间
    }

    // 两个条件同时满足，才允许切回白天
    return 1;
}

int SD3403_ISP_TUNING::check_switch_to_night(int vi_pipe)
{
    unsigned long long ev;

    if (get_ev_index(vi_pipe, &ev) != 0) {
        return 0;
    }

    // 白天模式下，只需 EV 值持续升高并超过阈值，即判定为夜间
    if (ev > EV_THRESHOLD_DAY_TO_NIGHT) {
        return 1;
    }
    return 0;
}
