/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	at handle
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __AT_CMD_HANDLE_H__
#define __AT_CMD_HANDLE_H__

#include "header.h"


// ÿһ��ATָ��������ʱ��
#define  AT_CMD_INTERVAL_TIME_OUT					2200

// ��ָ�����̶�
#define  AT_CMD_ANALYSIS_BUF_LEN					1024

// AT ָ������ṹ��
typedef struct _AT_CMD_ANALYSIS_ST_
{
	
	UINT32 end_at_time;
	UINT32 at_len;
	UCHAR8 at_buf[AT_CMD_ANALYSIS_BUF_LEN];
} AT_CMD_ANALYSIS;


extern AT_CMD_ANALYSIS g_at_analysis;

// ��������
void at_cmd_extern_tx_string( UCHAR8 * p_str );
void at_RF_extern_tx_string( UCHAR8 * p_str );
void at_cmd_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len );
void at_RF_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len );

char *Util_convertHex2Str(uint8_t *Hex, uint16_t Len);

UCHAR8 at_cmd_extern_analysis_special_cmd_find( void );
UCHAR8 at_cmd_extern_analysis_special_cmd_find_OTPburn( void );
UCHAR8 at_cmd_extern_analysis_special_firmware_find( void );
UCHAR8 at_cmd_extern_analysis_uart_fifo( UCHAR8 tmp);
UCHAR8 at_cmd_extern_analysis_uart_fifo_firmware( UCHAR8 tmp);
UCHAR8 at_cmd_extern_analysis_uart_fifo_OTPburn( UCHAR8 tmp);

void at_cmd_extern_reset_dev_state( void );
void at_cmd_extern_into_factory_handle(void);


void at_cmd_extern_pkt_main_handle(void);


void bouffalo_isp_extern_device_start_burn(void);
void bouffalo_isp_extern_device_end_burn(void);
void bouffalo_isp_extern_device_fail_burn( void );

UCHAR8 at_cmd_extern_into_OTPburnmode();
UCHAR8 at_cmd_extern_RF_into_OTPburnmode();
UCHAR8 at_cmd_extern_OTPburnmode_write_dev_license();

UCHAR8 at_cmd_extern_OTPburnmode_write_deviceid();
UCHAR8 at_cmd_extern_OTPburnmode_continue_write_deviceid();

UCHAR8 at_cmd_extern_OTPburnmode_frist_write_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_second_write_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_third_write_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_fourth_write_apikey();

UCHAR8 at_cmd_extern_OTPburnmode_frist_check_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_second_check_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_third_check_apikey();
UCHAR8 at_cmd_extern_OTPburnmode_fourth_check_apikey();

UCHAR8 at_cmd_extern_OTPburnmode_check_deviceid();
UCHAR8 at_cmd_extern_OTPburnmode_continue_check_deviceid();

UCHAR8 at_cmd_extern_OTPburnmode_compare_check_result();

#endif


