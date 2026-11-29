#ifndef __ISP_TUNING_HPP__
#define __ISP_TUNING_HPP__

#include <iostream>
#include "sd3403_video.hpp"
#include "def.h"

class SD3403_ISP_TUNING
{
public:
    SD3403_ISP_TUNING(){};
    ~SD3403_ISP_TUNING(){};
    // pipe: 0=sensor0, 1=sensor1；set返回0成功，-1失败；get失败返回-1
    // 亮度，范围0-100，写CSC luma
    int brightness_set(uint8_t pipe, uint16_t v);
    uint16_t brightness_get(uint8_t pipe);
    // 对比度，范围0-100，写CSC contr
    int contrast_set(uint8_t pipe, uint16_t v);
    uint16_t contrast_get(uint8_t pipe);
    // 色调，范围0-100，写CSC hue
    int hue_set(uint8_t pipe, uint16_t v);
    uint16_t hue_get(uint8_t pipe);
    // ae抗闪频率，0=关闭，1=50Hz，2=60Hz
    int power_line_frequency_set(uint8_t pipe, uint8_t v);
    uint8_t power_line_frequency_get(uint8_t pipe);
    //饱和度，范围0-100，写CSC satu
    int saturation_set(uint8_t pipe, uint16_t v);
    uint16_t saturation_get(uint8_t pipe);
    //锐度，范围0-100，0关闭，映射sharpen强度
    int sharpness_set(uint8_t pipe, uint16_t v);
    uint16_t sharpness_get(uint8_t pipe);
    //ae旁路，0=AE正常工作，1=旁路AE
    int ae_bypass_set(uint8_t pipe, uint8_t v);
    uint8_t ae_bypass_get(uint8_t pipe);
    //ae模式，0=自动，1=手动
    int ae_mode_set(uint8_t pipe, uint8_t v);
    uint8_t ae_mode_get(uint8_t pipe);
    //手动曝光时间，单位us，设置后切到手动AE
    int exposure_time_set(uint8_t pipe, uint32_t v);
    uint32_t exposure_time_get(uint8_t pipe);
    //模拟增益，SDK原始22.10格式，0x400表示1x
    int a_gain_set(uint8_t pipe, uint32_t v);
    uint32_t a_gain_get(uint8_t pipe);
    //sensor数字增益，SDK原始22.10格式，0x400表示1x
    int d_gain_set(uint8_t pipe, uint32_t v);
    uint32_t d_gain_get(uint8_t pipe);
    //ISP数字增益，SDK原始22.10格式，0x400表示1x
    int isp_d_gain_set(uint8_t pipe, uint32_t v);
    uint32_t isp_d_gain_get(uint8_t pipe);
    //awb旁路，0=AWB正常工作，1=旁路AWB
    int awb_bypass_set(uint8_t pipe, uint8_t v);
    uint8_t awb_bypass_get(uint8_t pipe);
    //awb模式，0=自动，1=手动
    int awb_mode_set(uint8_t pipe, uint8_t v);
    uint8_t awb_mode_get(uint8_t pipe);
    //手动白平衡色温，单位K，设置后切到手动AWB；get读取当前检测色温
    int awb_temp_set(uint8_t pipe, uint16_t v);
    uint16_t awb_temp_get(uint8_t pipe);
    //手动AWB增益，SDK原始4.8格式，0x100表示1x，设置后切到手动
    int awb_gain_set(uint8_t pipe, uint16_t r_gain, uint16_t gr_gain, uint16_t gb_gain, uint16_t b_gain);
    //分别读取手动AWB的R/Gr/Gb/B增益
    uint16_t awb_r_gain_get(uint8_t pipe);
    uint16_t awb_gr_gain_get(uint8_t pipe);
    uint16_t awb_gb_gain_get(uint8_t pipe);
    uint16_t awb_b_gain_get(uint8_t pipe);
    //颜色偏色调整，R/G/B范围0-100，0为中性，映射color_tone增益
    int color_tone_set(uint8_t pipe, uint16_t r, uint16_t g, uint16_t b);
    //分别读取颜色偏色R/G/B值，0为中性
    uint16_t color_tone_r_get(uint8_t pipe);
    uint16_t color_tone_g_get(uint8_t pipe);
    uint16_t color_tone_b_get(uint8_t pipe);
    //gamma开关，0=关闭，1=开启
    int gamma_enable_set(uint8_t pipe, uint8_t v);
    uint8_t gamma_enable_get(uint8_t pipe);
    //gamma曲线，0=默认，1=sRGB，2=HDR不支持，3=用户自定义
    int gamma_curve_set(uint8_t pipe, uint16_t v);
    uint16_t gamma_curve_get(uint8_t pipe);
    //dehaze/去雾开关，0=关闭，1=开启
    int dehaze_enable_set(uint8_t pipe, uint8_t v);
    uint8_t dehaze_enable_get(uint8_t pipe);
    //dehaze模式，0=自动，1=手动
    int dehaze_mode_set(uint8_t pipe, uint8_t v);
    uint8_t dehaze_mode_get(uint8_t pipe);
    //dehaze强度，范围0-100，设置后切到手动
    int dehaze_strength_set(uint8_t pipe, uint16_t v);
    uint16_t dehaze_strength_get(uint8_t pipe);
    //drc/动态范围压缩开关，0=关闭，1=开启
    int drc_enable_set(uint8_t pipe, uint8_t v);
    uint8_t drc_enable_get(uint8_t pipe);
    //drc模式，0=自动，1=手动
    int drc_mode_set(uint8_t pipe, uint8_t v);
    uint8_t drc_mode_get(uint8_t pipe);
    //drc强度，范围0-100，设置后切到手动
    int drc_strength_set(uint8_t pipe, uint16_t v);
    uint16_t drc_strength_get(uint8_t pipe);
    //nr/降噪开关，0=关闭，1=开启
    int nr_enable_set(uint8_t pipe, uint8_t v);
    uint8_t nr_enable_get(uint8_t pipe);
    //nr模式，0=自动，1=手动
    int nr_mode_set(uint8_t pipe, uint8_t v);
    uint8_t nr_mode_get(uint8_t pipe);
    //nr强度，范围0-100，映射到TNR手工强度
    int nr_strength_set(uint8_t pipe, uint16_t v);
    uint16_t nr_strength_get(uint8_t pipe);
    //clut/三维查表开关，0=关闭，1=开启
    int clut_enable_set(uint8_t pipe, uint8_t v);
    uint8_t clut_enable_get(uint8_t pipe);
    //clut的R/G/B增益，范围0-100，映射到0-4095
    int clut_gain_set(uint8_t pipe, uint16_t r, uint16_t g, uint16_t b);
    //分别读取clut的R/G/B增益，范围0-100
    uint16_t clut_r_gain_get(uint8_t pipe);
    uint16_t clut_g_gain_get(uint8_t pipe);
    uint16_t clut_b_gain_get(uint8_t pipe);
    //bayershp/bayer锐化开关，0=关闭，1=开启
    int bayershp_enable_set(uint8_t pipe, uint8_t v);
    uint8_t bayershp_enable_get(uint8_t pipe);
    //bayershp强度，范围0-100，设置后切到手动
    int bayershp_strength_set(uint8_t pipe, uint16_t v);
    uint16_t bayershp_strength_get(uint8_t pipe);
    //ccm饱和度模式，0=自动，1=手动
    int ccm_saturation_mode_set(uint8_t pipe, uint8_t v);
    uint8_t ccm_saturation_mode_get(uint8_t pipe);
    //ccm饱和度，范围0-100，设置后切到手动
    int ccm_saturation_set(uint8_t pipe, uint16_t v);
    uint16_t ccm_saturation_get(uint8_t pipe);
    //获取亮度用于ircut
    int get_isp_average_brightness(int vi_pipe, unsigned char *brightness);
    int get_ev_index(int vi_pipe, unsigned long long *ev_index);
    int get_awb_rgb(int vi_pipe, unsigned short *r, unsigned short *g, unsigned short *b);
    int check_switch_to_day(int vi_pipe);
    int check_switch_to_night(int vi_pipe);
private:
    #define EV_THRESHOLD_DAY_TO_NIGHT   30000000ULL     //// EV 指数高于此值，认为“环境已变暗”
    #define EV_THRESHOLD_NIGHT_TO_DAY   20000000ULL  // EV 指数低于此值，认为“环境已变亮”
    #define IR_RATIO_THRESHOLD          1.5f         // R/G 比值上限，超过此值认为红外占比过大
};

#endif
