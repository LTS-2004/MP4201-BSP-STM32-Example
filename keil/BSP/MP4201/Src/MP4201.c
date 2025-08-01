// /********************************************************************************
// * @author: LTS
// * @date: 25-7-19 下午1:52
// * @version: 1.0
// * @description:
// ********************************************************************************/

#include "MP4201.h"

hMP4201_t MP4201;

void get_mp4021_all_MFR_CTRL_info(hMP4201_t *mp4201)
{
    get_mp4201_MFR_CTRL1_reg_info(mp4201);
    get_mp4201_MFR_CTRL2_reg_info(mp4201);
    get_mp4201_MFR_CTRL3_reg_info(mp4201);
    get_mp4201_MFR_CTRL4_reg_info(mp4201);
    get_mp4201_MFR_CTRL5_reg_info(mp4201);

    get_mp4201_MFR_OCP_CTRL_reg_info(mp4201);
    get_mp4201_MFR_OVP_CTRL_reg_info(mp4201);
}

void get_mp4201_OTP_info(hMP4201_t *mp4201)
{
    get_MFR_OTP_configuration_code_info(mp4201);
    get_MFR_OTP_revision_number_info(mp4201);
}

void get_mp4201_all_read_data_info(hMP4201_t *mp4201)
{
    get_mp4201_average_vin_info(mp4201);
    get_mp4201_average_iin_info(mp4201);
    get_mp4201_average_vout_info(mp4201);
    get_mp4201_average_iout_info(mp4201);
    get_mp4201_average_temperature_info(mp4201);
}

void get_mp4201_all_info(hMP4201_t *mp4201)
{
    get_mp4021_all_MFR_CTRL_info(mp4201);
    mp4201_read_operation_status(mp4201);
    mp4201_read_vout_set(mp4201);
    mp4201_read_vin_reg_thld_set(mp4201);
    mp4201_read_iout_oc_fault_limit_set(mp4201);
    mp4201_read_iin_oc_fault_limit_set(mp4201);
    mp4201_read_battery_pre_charge_current_set(mp4201);
    get_mp4201_status_info(mp4201);
    get_mp4201_status_temperature_info(mp4201);
    get_mp4201_all_read_data_info(mp4201);
    get_mp4201_OTP_info(mp4201);
}


/**
 * @brief 重置所有控制寄存器，会将输出关闭！！！
 * @param mp4201
 */
void mp4201_reset_all_MRF_CTRL_reg(hMP4201_t *mp4201)
{
    mp4201_operation_set(mp4201,false);

    Reset_mp4201_MFR_CTRL1(mp4201);
    Reset_mp4201_MFR_CTRL2(mp4201);
    Reset_mp4201_MFR_CTRL3(mp4201);
    Reset_mp4201_MFR_CTRL4(mp4201);
    Reset_mp4201_MFR_CTRL5(mp4201);

    Reset_mp4201_MFR_OVP_CTRL(mp4201);
    Reset_mp4201_MFR_OCP_CTRL(mp4201);

    //验证更新信息
    get_mp4021_all_MFR_CTRL_info(mp4201);
}
// // @todo 需要更新写入内部flash的程序
// void Is_init_first_mp4201(hMP4201_t *mp4201)
// {
//
// }

/**
 * @brief 配置MP4201功能
 * @param mp4201
 */
void MP4201_Init(hMP4201_t *mp4201)
{
    mp4201->Device_Address = MP4201_ADDR;

    get_mp4201_all_info(mp4201);

    mp4201_operation_set(mp4201,false);
    mp4201_vout_set(mp4201, 5.0f);
    mp4201_vin_reg_thld_set(mp4201, 48.0f);
    mp4201_iin_oc_fault_limit_set(mp4201, 10.0f);
    mp4201_iout_oc_fault_limit_set(mp4201, 2.0f);
	// mp4201_battery_pre_charge_current_set(mp4201,0.1f);
	
    mp4201_DIR_set(mp4201, true);
    mp4201_OCP_Mode_set(mp4201, CONSTANT_MODE);
    mp4201_ADC_FORCED_enable_set(mp4201, true);
    get_mp4201_all_info(mp4201);
	mp4201_clear_faults(mp4201);
    mp4201_operation_set(mp4201,true);
}