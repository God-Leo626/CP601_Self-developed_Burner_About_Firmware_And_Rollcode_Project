/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2023-10-16 14:06:25
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-08-22 17:38:23
 * @FilePath: \project\source\at_cmd\at_cmd_handle.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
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

#include "Header.h"



// ATָ������ṹ��
AT_CMD_ANALYSIS g_at_analysis;
static volatile unsigned int now_license_used_index = 0;
extern int UART1_RECVIVE;
/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_tx_string( UCHAR8 * p_str )
{
	uart_extern_burn_and_at_uart_tx_buf( p_str, strlen( (CHAR8 *)p_str ) );
}

void at_RF_extern_tx_string( UCHAR8 * p_str )
{
	uart3_extern_burn_and_at_uart3_tx_buf( p_str, strlen( (CHAR8 *)p_str ) );
}
/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
void ToLowerCase(unsigned char *chars, size_t length) {
    for (size_t i = 0; i < length; i++) {
        if (isupper(chars[i])) {
            chars[i] = tolower(chars[i]);
        }
    }
}

unsigned char hexCharToValue(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return 10 + c - 'A';
    if (c >= 'a' && c <= 'f') return 10 + c - 'a';
    return 0;  // 如果不是有效的十六进制字符，则返回0
}

// 函数用于将十进制字符数组转换为十六进制值数组
void decimalCharsToHex(unsigned char *decimalChars, unsigned char *hexValues, size_t length) 
{
    for (size_t i = 0; i < length; i += 2) {
        unsigned char highNibble = hexCharToValue(decimalChars[i]);
        unsigned char lowNibble = hexCharToValue(decimalChars[i + 1]);
        hexValues[i / 2] = (highNibble << 4) | lowNibble;
    }
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
//参数1为原始数据，参数2为数组长度，参数三为转出来的字符串
void hex_to_asciistring(UCHAR8* str,u32 size,UCHAR8* str1)
{
	u8 deposit [2];
	int i = 0;
	u8 j = 0;
 
	for(i = 0; i < size; i++)
	{
		deposit[1] = str[i] & 0x0F;
		deposit[0] = (str[i] & 0xF0) >> 4;
		for(j = 0; j < 2; j++)
		{
			switch(deposit[j])
			{
				case 0x00:
					str1[i*2+j] = '0';
					break;
				case 0x01:
					str1[i*2+j] = '1';
					break;
				case 0x02:
					str1[i*2+j] = '2';
					break;
				case 0x03:
					str1[i*2+j] = '3';
					break;
				case 0x04:
					str1[i*2+j] = '4';
					break;
				case 0x05:
					str1[i*2+j] = '5';
					break;
				case 0x06:
					str1[i*2+j] = '6';
					break;
				case 0x07:
					str1[i*2+j] = '7';
					break;
				case 0x08:
					str1[i*2+j] = '8';
					break;
				case 0x09:
					str1[i*2+j] = '9';
					break;
				case 0x0A:
					str1[i*2+j] = 'a';
					break;
				case 0x0B:
					str1[i*2+j] = 'b';
					break;
				case 0x0C:
					str1[i*2+j] = 'c';
					break;
				case 0x0D:
					str1[i*2+j] = 'd';
					break;
				case 0x0E:
					str1[i*2+j] = 'e';
					break;
				case 0x0F:
					str1[i*2+j] = 'f';
					break;
				default:
					return ;
			}
	  }
	}
  return ;
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len )
{
	uart_extern_burn_and_at_uart_tx_buf( p_tx_buf, len );
}

void at_RF_extern_tx_cmd( UCHAR8 * p_tx_buf, UINT16 len )
{
	uart3_extern_burn_and_at_uart3_tx_buf( p_tx_buf, len );
}
/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_reset_dev_state( void )
{
	memset((void *)(&system_run_ram.dev_work_state), 0 , sizeof(DEV_WORK_STATE) );
}

/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
// 返回0 的情况下 会退出缓存区数据的判断 所以返回0只有的得到想要的结果后才能返回
// 返回1 的情况下 会继续缓存区数据的判断 
UCHAR8 at_cmd_extern_analysis_special_cmd_find( void )
{
	UCHAR8 *p_fwver= NULL; 
	UCHAR8 *p_find_chip_id = NULL;
	UCHAR8 *p_chip_id   = NULL;

	UCHAR8 *p_find_license   = NULL;
	UCHAR8 *p_license   = NULL;

	static UCHAR8  find_fw_sign = 0;
	UCHAR8 i = 0;

	if(find_fw_sign == 0)
	{
		p_fwver =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("FWRF-"));
		if(p_fwver != NULL)
		{
			TRACE_WP("find fw  = %s ",p_fwver + strlen("FWRF-"));
			find_fw_sign = 1;
		}
		else
		{
			TRACE_WP("\r\n NO find fw \r\n");
			return 2;
		}
	}

	p_find_chip_id =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("R:") );
	if ( p_find_chip_id != NULL )
	{
		memset(system_run_ram.dev_work_state.chip_id,0,sizeof(system_run_ram.dev_work_state.chip_id));
		p_chip_id = system_run_ram.dev_work_state.chip_id;
		sscanf(p_find_chip_id + 2,"%02x%02x%02x%02x",p_chip_id,p_chip_id+1,p_chip_id+2,p_chip_id+3 );
		TRACE_WP("MAC/ GUNMA /CHIPID= ");
		for(i = 0 ; i < 4; i++)
		{
			TRACE_WP("%02X ",*(system_run_ram.dev_work_state.chip_id+i));
		}
		TRACE_WP("\r\n");
	}

	p_find_license =  StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("N:") );
	if ( p_find_license != NULL )
	{
		memset(system_run_ram.dev_work_state.read_license,0,sizeof(system_run_ram.dev_work_state.read_license));
		p_license = system_run_ram.dev_work_state.read_license;
		sscanf(p_find_license + 2,"%02x%02x%02x%02x%02x",p_license,p_license+1,p_license+2,p_license+3,p_license+4);
		TRACE_WP("license = ");
		for(i = 0 ; i < 5; i++)
		{
			TRACE_WP("%02X ",*(system_run_ram.dev_work_state.read_license+i));
		}
		TRACE_WP("\r\n");
		
		find_fw_sign = 0;
		
		if(system_run_ram.wait_chip_work_mode == 2)
		{
			TRACE_WP("---------\r\n");
			system_run_ram.dev_work_state.pow_check_license_sign = 1;
			system_run_ram.dev_work_state.in_factory_mode = 1;
			return 1;
		}
	}

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("ERROR") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}
	
	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("UNDEFINE") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}

	return 1;
}

UCHAR8 at_cmd_extern_analysis_special_cmd_find_OTPburn( void )
{
//	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
//	{
//		TRACE_WP("\r\nGET-->#OK>>:\r\n");
//		return 1;
//  }
//	
//	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
//	{
//		TRACE_WP("\r\nGET-->#ER>>:\r\n");
//		return 0;
//  }
	
	return 2;
}

UCHAR8 at_cmd_extern_analysis_special_firmware_find( void )
{
	if( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP601A-MDBLE") ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("SWITCH-CP601AE-HENGSHEN") ) ) )	
	{
		system_run_ram.dev_work_state.read_ahead_rollcode_sign = 1;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}	//// 2024 5 13  V1.1  支持CP601A-MDBLE-B-1.2.0   // 之前是CP601A-MDBLE-A-1.0.0
	else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("MDBLE3-RMT-CP6018") ) )	
	{
		system_run_ram.dev_work_state.read_ahead_rollcode_sign = 1;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}	
	else if( (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA02PWMBE_CP601AE-BAIER") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA02PWMBE-CP601AE-BAIER") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA02PWMQXD-CP601AE-QIXINDA") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA02PWM-CP601AE-QIKE1") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA05PWMBE-CP601AE-BAIER") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}//// 2024 7 30       支持FWLED-CPA02PWMBE-CP601AE-BAIER-V1.0.0 (SOP16)
	else if ( ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP01MD-SERIALTR_CP601A") ) ) || ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("LATACP01-SERIALTR_CP601A") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}			//// 2024 7 25       支持FWTRX_CP01MD-SERIALTR_CP601A-v1.0.11
	else if ( (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA5IIC110V") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA5IIC220V") ) ) || (NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPA5IIC110VXS") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}//可支持05.01.04.0228和05.01.04.0227和05.01.04.0257烧录
	else if ( ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP4TUB2HY-SHUTTER-CP1024E") ) ) || ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP4MODE2HY-SHUTTER-CP1024E") ) ) || ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP4MODE2YNT-SHUTTER-CP1024E") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}	
	else if ( ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("FANLIGHT-CP601AE-HENGSHEN") ) ) || ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CPAMYSLIGHTHS-LIGHT-CP601AE") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}	
	else if ( ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP4RADARMY-SWITCH-CP1024") ) ) || ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("CP4SMART-SWITCHES-CP1024") ) ) )	
	{
		system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
		system_run_ram.dev_work_state.rollcode_check_sign = 2;
		system_run_ram.dev_work_state.first_reset_sign = 1;
		return 0;
	}	
	else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("ERROR") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}
	else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("UNDEFINE") ) )	
	{
		// ָ��Ӧ���������
		return 2;
	}
	else return 1;
}
/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ     �� 	0 : δ�ҵ�һ��������ָ���ָ��账��
					1 : �ҵ�һ�����ָ��
					2 : �ҵ�һ������ָ�����ָ�����ERROR ��UNDEFINE
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_analysis_uart_fifo( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;

	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
	}
	
	last_time = time_system_now_time;

	if ( 0 == g_at_analysis.at_len )	
	{
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;		
			ret = at_cmd_extern_analysis_special_cmd_find();
			return ret;	
		}
		
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			g_at_analysis.at_len = 0;		
		}
	}
	return 0;
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_analysis_uart_fifo_firmware( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;

	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		g_at_analysis.at_len = 0;
	}
	
	last_time = time_system_now_time;

	if ( 0 == g_at_analysis.at_len )	
	{
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;		
			ret = at_cmd_extern_analysis_special_firmware_find();
			return ret;	
		}
		
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			g_at_analysis.at_len = 0;		
		}
	}
	return 2;
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_analysis_uart_fifo_OTPburn( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;

	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		g_at_analysis.at_len = 0;
	}
	
	last_time = time_system_now_time;

	if ( 0 == g_at_analysis.at_len )	
	{
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;		
			ret = at_cmd_extern_analysis_special_cmd_find_OTPburn();
			return ret;	
		}
		
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			g_at_analysis.at_len = 0;		
		}
	}
	return 2;
}

uint8_t factory_crc(uint8_t *buf,uint8_t len){
    uint8_t i = 0;
    uint8_t x = 0;
  
    for(i=0; i<len; i++){
        x = x^(*(buf+i));
    }
  
    return x;
}

uint8_t add_crc(uint8_t *buf,uint8_t len){
    uint8_t i = 0;
    uint8_t x = 0;
  
    for(i=0; i<len; i++){
        x +=(*(buf+i));
    }
    return x;
}

static char BL702_static_verification_cmd(unsigned char *p_input_save_fifo_buf  , unsigned short int input_num)
{
    unsigned char i = 0;
    unsigned char fcs = 0;    //�Լ������У��ֵ
    unsigned char cmd_fcs = 0;//CMD�Ӷ�ȡ��У��ֵ
    unsigned char len = 0;    //CMD�ж�ȡ�����ݳ���
    for ( i = 0; i < input_num; i++)
    {
        //�ж�֡ͷ
        if(p_input_save_fifo_buf[i] == 0x7f) 
        {
           //�õ�����
           len = p_input_save_fifo_buf[i+1];
           //��ȡfcsУ��
           cmd_fcs = p_input_save_fifo_buf[i+len-1];
           //�Լ������У��ֵ
           fcs = factory_crc(&p_input_save_fifo_buf[i+1], len - 2);
        //    TRACE_WP("fcs = %x\r\n",fcs);
        //    TRACE_WP("len = %d\r\n", p_input_save_fifo_buf[i + 1]);
        //    TRACE_WP("cmd_fcs= %x\r\n",cmd_fcs);
           if(fcs == cmd_fcs)
           {
               //��ʾ�ɹ��ҵ����õ���Ϣ
        	  // p_find_cmd_position = &p_input_save_fifo_buf[i];
        	   return 1;
           }
        }
    }
  //  p_find_cmd_position = NULL;
    return 0;
}

static char static_verification_cmd(unsigned char *p_input_save_fifo_buf  , unsigned short int input_num)
{
    unsigned char i = 0;
    unsigned char fcs = 0;    //�Լ������У��ֵ
    unsigned char cmd_fcs = 0;//CMD�Ӷ�ȡ��У��ֵ
    unsigned char len = 0;    //CMD�ж�ȡ�����ݳ���
    for ( i = 0; i < input_num; i++)
    {
        if((p_input_save_fifo_buf[i] == 0xAA) && (p_input_save_fifo_buf[i + 1] == 0x55) ) 
        {
           len = p_input_save_fifo_buf[i+4];  
           cmd_fcs = p_input_save_fifo_buf[i+len+5];
           fcs = add_crc(&p_input_save_fifo_buf[i+2], len + 3);
           TRACE_WP("fcs = %x\r\n",fcs);
           TRACE_WP("len = %d\r\n", len);
           TRACE_WP("cmd_fcs= %x\r\n",cmd_fcs);
           if(fcs == cmd_fcs)
           {
               TRACE_WP("find cmd = SUCCESS\r\n");
        	   return 1;
           }
        }
    }
    return 0;
}

UCHAR8 at_cmd_extern_analysis_special_find_hex_cmd( void )
{
	if ( static_verification_cmd( g_at_analysis.at_buf , g_at_analysis.at_len) == 1 )
	{
		return 1;
	}
	else
	{
		return 2; //���ض������������
	}
}

UCHAR8 at_cmd_extern_analysis_uart_fifo_hex_cmd( UCHAR8 tmp)
{
	UCHAR8 ret;
	UINT32 now_time;
	static UINT32 last_time;
	static UCHAR8 find_cmd_head_sign = 0;

	// AT ָ���������ʱ�ж�
	now_time = time_system_now_time;
	now_time = now_time-last_time;
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		//TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
		find_cmd_head_sign = 0;
	}
	last_time = time_system_now_time;

	// AT����Ϊ��
	if ( (0 == find_cmd_head_sign) || (g_at_analysis.at_len == 0) )	
	{
		if(tmp == 0xAA)
		{
			g_at_analysis.at_len = 0;
			find_cmd_head_sign = 1;
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;
		}
	}
	else 
	{
		// �������ݵ�AT����
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = time_system_now_time;
		// �յ������ַ�(ASCII�����ڿո���ǰ���ַ��������ո�)���ж�ΪAT�������
		if ( g_at_analysis.at_buf[4] + 6 == g_at_analysis.at_len )	
		{
			// ����ָ���
			ret = at_cmd_extern_analysis_special_find_hex_cmd();
			return ret;	
		}
		// AT������ �������ݣ����½���
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			find_cmd_head_sign = 0;
			//TRACE_WP("[AT CMD]lost at more len %d\r\n",AT_CMD_ANALYSIS_BUF_LEN);
			g_at_analysis.at_len = 0;		
		}
	}
	return 0;

}

#define AT_CMD_ERROR

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_find_cmd_error( void )
{

	// AT ָ���쳣�ж�
	system_run_ram.at_bl_chip_fail_tick++;
	if(system_run_ram.at_bl_chip_fail_tick >=3 )
	{
		TRACE_WP("[at]at cmd error more than %d timers \r\n",system_run_ram.at_bl_chip_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	
	return RETURN_SUCCESS;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_find_cmd_time_out( void )
{
	
	// AT ָ���쳣�ж�
	system_run_ram.at_bl_chip_fail_tick++;
	if(system_run_ram.at_bl_chip_fail_tick >= 3 )
	{
		TRACE_WP("[at]at cmd error more than %d timers \r\n",system_run_ram.at_bl_chip_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	return RETURN_SUCCESS;
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPmode_find_cmd_fail( void )
{
	// AT ָ���쳣�ж�
	system_run_ram.OTPmode_work_fail_tick++;
	if(system_run_ram.OTPmode_work_fail_tick >= 10 )
	{
		TRACE_WP("Entre OTPmode fail more than %d timers \r\n",system_run_ram.OTPmode_work_fail_tick);
		bouffalo_isp_extern_device_fail_burn();
	}
	return RETURN_SUCCESS;
}

UCHAR8 at_cmd_extern_read_dev_server_license_id( void )
{
	int i;
	UCHAR8 ret;
	UCHAR8 dat;

	//TRACE_WP("AT+SERVER_DEV_ID?\r\n");
	uart_fifo_extern_clear_fifo();
	at_cmd_extern_tx_string("AT+SERVER_DEV_ID?\r\n");
	us_nop_delay(10000);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}
			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
			// Э�����
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("AT+SERVER_DEV_ID=1") ) )
				{
					TRACE_WP("[WAIT]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );

					// server license ID ��ȡ�ɹ� �Ѿ���¼��license
					system_run_ram.dev_work_state.get_license_id = 1;
					system_run_ram.dev_work_state.license_id_state = 1;
					system_run_ram.at_bl_chip_fail_tick = 0;
					// Э�鴦����ɺ��������������ݰ�����
					g_at_analysis.at_len = 0;	
					return RETURN_SUCCESS;
				}
				else
				{  
					// ��δ��¼License ����
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					system_run_ram.dev_work_state.license_id_state = 3;
					system_run_ram.dev_work_state.get_license_id = 1;
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			// ����error ��ɾ��license Ȼ��������¼
			else if( ret == 2 )
			{
				// ��֧��ָ��
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				system_run_ram.dev_work_state.license_id_state = 2;
				system_run_ram.dev_work_state.get_license_id = 1;
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}

	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
	
}

#define AT_WRITE_LICENSE

/************************************************************************************************
* ���������� 	 
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_write_dev_send_data_info(UINT32 used_index)
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i,j;
	UCHAR8 chip_id[32];
	UCHAR8 *p_mac = NULL;			

	
	data_info_file_extern_setting_specified_param(now_license_used_index ,
	1, time_system_now_time , system_run_ram.dev_work_state.chip_id );

	
	// ִ���������
	if(now_license_used_index < system_run_ram.record_data_info.record_total_count )
	{
		system_run_ram.record_data_info.record_now_used = now_license_used_index+1;
	}
	else
	{
		// ��Ч������ �ﵽ���count
		// �ж��Ƿ���Ҫִ��������¼
		if( system_run_ram.uart_burn_data)
		{
			// ����¼����
			system_run_ram.burn_state |= 0x80;
			TRACE_WP("ERROR AT FILE IS ALL USED \r\n");
		}
		else
		{
			// ������¼����
			TRACE_WP("NOT BURN DATA IN \r\n");
		}
		
		system_run_ram.record_data_info.record_now_used = system_run_ram.record_data_info.record_total_count;
		return RETURN_SUCCESS;
	} 
	TRACE_WP("used_index =%d,record_now_used=%d,record_total=%d\r\n",now_license_used_index,
			system_run_ram.record_data_info.record_now_used, system_run_ram.record_data_info.record_total_count );
	system_run_ram.record_data_info.record_already_used_count = system_run_ram.record_data_info.record_now_used;
						
	return RETURN_SUCCESS;
}

 /**************************CRC32校验*******************************************
* Name: CRC-32 x32+x26+x23+x22+x16+x12+x11+x10+x8+x7+x5+x4+x2+x+1
* Poly: 0x4C11DB7
* Init: 0xFFFFFFF
* Refin: True
* Refout: True
* Xorout: 0xFFFFFFF
* Alias: CRC_32/ADCCP
* Use: WinRAR,ect.
*****************************************************************************/
uint32_t crc32(uint8_t *data, uint16_t length)
{
	uint8_t i;
	uint32_t crc = 0xffffffff; 	// Initial value
	while(length--)
	{
		crc ^= *data++;	 // crc ^= *data; data++;
		for (i = 0; i < 8; ++i)
		{
			if (crc & 1)
			crc = (crc >> 1) ^ 0xEDB88320;    // 0xEDB88320= reverse 0x04C11DB7
			else
			crc = (crc >> 1);
		}
	}
	return ~crc;
}  

UCHAR8 info_json_buf[512];
UCHAR8 info_json_sha256[100];
int info_json_len = 0;
/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_write_dev_server_license( void )
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i,k;
	UCHAR8 buf[32];
	UCHAR8 seng_cmd_buf[50];
	UCHAR8 deviceID[10] = {0};
	UCHAR8 apikey[20] = {0};
	UCHAR8 sta_mac[10] = {0};
	UINT32 crc_data = {0};

	UINT32 used_index;
	int info_json_len;
	
	TRACE_WP( " AT  at_cmd_extern_write_dev_server_license \r\n");

	used_index = data_info_file_extern_read_one_data_for_json(deviceID,apikey,sta_mac);

	if( used_index == 0xffffffff )
	{
		// �쳣 ����

		return RETURN_ERROR;
	}
	now_license_used_index = used_index;

	memset(system_run_ram.dev_work_state.write_license,0,20);

	seng_cmd_buf[0] = 0x7f;
	seng_cmd_buf[1] = 0x25;
	seng_cmd_buf[2] = 0x03;
	seng_cmd_buf[3] = 0x09;
	seng_cmd_buf[4] = 0x80;

	for(k = 0 ; k < 5 ; k++)
	{
		seng_cmd_buf[5 + k] = deviceID[k];
		system_run_ram.dev_work_state.write_license[k] = deviceID[k];
	}

	for(k = 0 ; k < 16 ; k++)
	{
		seng_cmd_buf[10 + k] = apikey[k];
	}	

	for(k = 0 ; k < 6 ; k++)
	{
		seng_cmd_buf[26 + k] = sta_mac[k];
	}	
	crc_data = crc32(&seng_cmd_buf[5],27);

	seng_cmd_buf[32] = (crc_data >> 24) & 0x000000ff;
	seng_cmd_buf[33] = (crc_data >> 16) & 0x000000ff;
	seng_cmd_buf[34] = (crc_data >> 8) & 0x000000ff;
	seng_cmd_buf[35] = crc_data & 0x000000ff;
 

	seng_cmd_buf[0x24] = factory_crc(&seng_cmd_buf[1], seng_cmd_buf[1] - 2);	


	TRACE_WP("send_buf \r\n");

	for(k = 0 ; k < 0x25 ; k++)
	{
		TRACE_WP("%02x ",seng_cmd_buf[k]);
	}	
	TRACE_WP("\r\n");

	uart_fifo_extern_clear_fifo();

	at_cmd_extern_tx_cmd(seng_cmd_buf,seng_cmd_buf[1]);
	us_nop_delay(10000);
#if DEBUG_TEST == 0

	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}

			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
		    TRACE_WP("0x%02x\r\n",dat);

			ret = at_cmd_extern_analysis_uart_fifo_hex_cmd(dat);
			if(ret == 1)
			{
				if( (g_at_analysis.at_buf[2] == 0x03) && (g_at_analysis.at_buf[3] ==  0x89) && ( g_at_analysis.at_buf[5] ==  0x00 ) )
				{			
					system_run_ram.dev_work_state.write_license_sign = 1;
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_SUCCESS;	
				}
				else
				{
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}


		
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}
#else
		system_run_ram.dev_work_state.write_license_sign = 1;
		g_at_analysis.at_len = 0;	
		uart_fifo_extern_clear_fifo();
		return RETURN_SUCCESS;		
#endif
	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
	
}


/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_write_dev_license( void )
{
	int j,k;
	UINT32 used_index;
	UCHAR8 deviceID[10] = {0};
	UCHAR8 apikey[20] = {0};

	TRACE_WP( "at_cmd_extern_OTPburnmode_write_dev_license \r\n");
	used_index = data_info_file_extern_read_one_data_for_json_OTPburn( deviceID, apikey );

	if( used_index == 0xffffffff )
	{
		// �쳣 ����
		return RETURN_ERROR;
	}
	
	now_license_used_index = used_index;
	memset(system_run_ram.dev_work_state.write_license,0,20);
	
	TRACE_WP( "deviceid:");
	for(j = 0 ; j < 5 ; j++)
	{
		system_run_ram.dev_work_state.write_license[j] = deviceID[j];
		TRACE_WP( "%02x",system_run_ram.dev_work_state.write_license[j] );
	}
	TRACE_WP( "\r\n" );
	
	TRACE_WP( "apikey:");
	for(k = 0 ; k < 16 ; k++)
	{
		system_run_ram.dev_work_state.write_apikey[k] = apikey[k];
		TRACE_WP( "%02x",system_run_ram.dev_work_state.write_apikey[k] );
	}	
	TRACE_WP( "\r\n" );
	
	system_run_ram.dev_work_state.write_license_sign = 1;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_write_deviceid( void )
{
  int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 deviceID_buf[20] = {0};
	UCHAR8 deviceID_get[20] = {0};
	UCHAR8 send_devideid_cmd_buf[50];
	UCHAR8 deviceid_write_flash_addr[20] = "1fff80e8";     //device_id：1fff80e8-1fff80ef   建议1fff80e8  1fff80ec  

	TRACE_WP( "at_cmd_extern_OTPburnmode_write_deviceid\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 0; j < 4; j++)
	{
		deviceID_buf[3-j] = system_run_ram.dev_work_state.write_license[j];
	}
	TRACE_WP( "converted deviceid:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",deviceID_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(deviceID_buf, 4, deviceID_get);
	printf( "deviceID_get_buf: %s\r\n",deviceID_get);
	TRACE_WP( "---------\r\n");

	memset(send_devideid_cmd_buf,0,50);
	strcpy(send_devideid_cmd_buf, "write");
	strcat(send_devideid_cmd_buf, deviceid_write_flash_addr);
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, deviceID_get);   //system_run_ram.dev_work_state.write_license[j]--->deviceID[10]
	strcat(send_devideid_cmd_buf, "\0");
	
	for(k = 0 ; k < 22 ; k++)
	{
		TRACE_WP("%c ",send_devideid_cmd_buf[k]);
	}	
	TRACE_WP("\r\n***********\r\n");
	TRACE_WP( "send_devideid_cmd_buf: %s\r\n",send_devideid_cmd_buf);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_devideid_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_continue_write_deviceid();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						system_run_ram.at_bl_chip_fail_tick = 0;
						system_run_ram.OTPmode_work_fail_tick = 0;
						system_run_ram.dev_work_state.write_deviceid_sign = 1;
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_write_deviceid_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_continue_write_deviceid( void )
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 continue_deviceID_buf[20] = {0};
	UCHAR8 continue_deviceID_get[20] = {0};
	UCHAR8 send_continue_devideid_cmd_buf[50];
	UCHAR8 continue_deviceid_write_flash_addr[20] = "1fff80ec";     //device_id：1fff80e8-1fff80ef   建议1fff80e8  1fff80ec

	TRACE_WP( "at_cmd_extern_OTPburnmode_continue_write_deviceid\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 4; j < 8; j++)
	{
		continue_deviceID_buf[7-j] = system_run_ram.dev_work_state.write_license[j];
	}
	TRACE_WP( "converted continue-deviceid:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",continue_deviceID_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(continue_deviceID_buf, 4, continue_deviceID_get);
	printf( "continue_deviceID_gett_buf: %s\r\n",continue_deviceID_get);
	TRACE_WP( "---------\r\n");

	memset(send_continue_devideid_cmd_buf,0,50);
	strcpy(send_continue_devideid_cmd_buf, "write");
	strcat(send_continue_devideid_cmd_buf, continue_deviceid_write_flash_addr);
	strcat(send_continue_devideid_cmd_buf, " ");
	strcat(send_continue_devideid_cmd_buf, continue_deviceID_get);   //system_run_ram.dev_work_state.write_license[j]--->deviceID[10]
	strcat(send_continue_devideid_cmd_buf, "\0");
	
	for(k = 0 ; k < 22 ; k++)
	{
		TRACE_WP("%c ",send_continue_devideid_cmd_buf[k]);
	}	
	TRACE_WP("\r\n***********\r\n");
	TRACE_WP( "send_continue_devideid_cmd_buf: %s\r\n",send_continue_devideid_cmd_buf);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_continue_devideid_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_continue_write_deviceid_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_frist_write_apikey( void )
{
	int i,j,m,p;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 frist_apikey_buf[20] = {0};
	UCHAR8 frist_apikey_get[20] = {0};
	UCHAR8 frist_send_apikey_cmd_buf[50];
	UCHAR8 frist_apikey_write_flash_addr[20] = "1fff80c8";    //api_key：1fff80c8-1fff80d7    建议1fff80c8  1fff80cc  1fff80d0  1fff80d4

	TRACE_WP("at_cmd_extern_OTPburnmode_frist_write_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

	for(j = 0; j < 4; j++)
	{
		frist_apikey_buf[3-j] = system_run_ram.dev_work_state.write_apikey[j];
	}
	TRACE_WP( "converted frist apikey:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",frist_apikey_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(frist_apikey_buf, 4, frist_apikey_get);
	printf( "frist_apikey_get_buf: %s\r\n",frist_apikey_get);
	TRACE_WP( "---------\r\n");
	
	memset(frist_send_apikey_cmd_buf,0,50);
	strcpy(frist_send_apikey_cmd_buf, "write");
	strcat(frist_send_apikey_cmd_buf, frist_apikey_write_flash_addr);
	strcat(frist_send_apikey_cmd_buf, " ");
	strcat(frist_send_apikey_cmd_buf, frist_apikey_get);   ////system_run_ram.dev_work_state.write_apikey[k]--->apikey[20]
	strcat(frist_send_apikey_cmd_buf, "\0");
	
	for(p = 0; p < 22; p++)
	{
		TRACE_WP( "%c ",frist_send_apikey_cmd_buf[p]);
	}
	TRACE_WP( "\r\n***********\r\n");
	TRACE_WP( "frist_send_apikey_cmd_buf: %s\r\n",frist_send_apikey_cmd_buf);
	us_nop_delay(10000);

	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(frist_send_apikey_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_second_write_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						system_run_ram.at_bl_chip_fail_tick = 0;
						system_run_ram.OTPmode_work_fail_tick = 0;
						system_run_ram.dev_work_state.write_apikey_sign = 1;
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_frist_write_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_second_write_apikey( void )
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 second_apikey_buf[20] = {0};
	UCHAR8 second_apikey_get[20] = {0};
	UCHAR8 second_send_apikey_cmd_buf[50];
  UCHAR8 second_apikey_write_flash_addr[20] = "1fff80cc";    //api_key：1fff80c8-1fff80d7    建议1fff80c8  1fff80cc  1fff80d0  1fff80d4

	TRACE_WP( "at_cmd_extern_OTPburnmode_second_write_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 4; j < 8; j++)
	{
		second_apikey_buf[7-j] = system_run_ram.dev_work_state.write_apikey[j];
	}
	TRACE_WP( "converted second apikey:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",second_apikey_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(second_apikey_buf, 4, second_apikey_get);
	printf( "second_apikey_get_buf: %s\r\n",second_apikey_get);
	TRACE_WP( "---------\r\n");

	memset(second_send_apikey_cmd_buf,0,50);
	strcpy(second_send_apikey_cmd_buf, "write");
	strcat(second_send_apikey_cmd_buf, second_apikey_write_flash_addr);
	strcat(second_send_apikey_cmd_buf, " ");
	strcat(second_send_apikey_cmd_buf, second_apikey_get);   ////system_run_ram.dev_work_state.write_apikey[k]--->apikey[20]
	strcat(second_send_apikey_cmd_buf, "\0");
	
	for(k = 0 ; k < 22 ; k++)
	{
		TRACE_WP("%c ",second_send_apikey_cmd_buf[k]);
	}	
	TRACE_WP("\r\n***********\r\n");
	TRACE_WP( "second_send_apikey_cmd_buf: %s\r\n",second_send_apikey_cmd_buf);
	us_nop_delay(10000);

	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(second_send_apikey_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0; 
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_third_write_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_second_write_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_third_write_apikey( void )
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 third_apikey_buf[20] = {0};
	UCHAR8 third_apikey_get[20] = {0};
	UCHAR8 third_send_apikey_cmd_buf[50];
  UCHAR8 third_apikey_write_flash_addr[20] = "1fff80d0";    //api_key：1fff80c8-1fff80d7    建议1fff80c8  1fff80cc  1fff80d0  1fff80d4

	TRACE_WP( "at_cmd_extern_OTPburnmode_third_write_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 8; j < 12; j++)
	{
		third_apikey_buf[11-j] = system_run_ram.dev_work_state.write_apikey[j];
	}
	TRACE_WP( "converted third apikey:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",third_apikey_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(third_apikey_buf, 4, third_apikey_get);
	printf( "third_apikey_get_buf: %s\r\n",third_apikey_get);
	TRACE_WP( "---------\r\n");

	memset(third_send_apikey_cmd_buf,0,50);
	strcpy(third_send_apikey_cmd_buf, "write");
	strcat(third_send_apikey_cmd_buf, third_apikey_write_flash_addr);
	strcat(third_send_apikey_cmd_buf, " ");
	strcat(third_send_apikey_cmd_buf, third_apikey_get);   ////system_run_ram.dev_work_state.write_apikey[k]--->apikey[20]
	strcat(third_send_apikey_cmd_buf, "\0");
	
	for(k = 0 ; k < 22 ; k++)
	{
		TRACE_WP("%c ",third_send_apikey_cmd_buf[k]);
	}	
	TRACE_WP("\r\n***********\r\n");
	TRACE_WP( "third_send_apikey_cmd_buf: %s\r\n",third_send_apikey_cmd_buf);
	us_nop_delay(10000);

	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(third_send_apikey_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_fourth_write_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_third_write_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_fourth_write_apikey( void )
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 fourth_apikey_buf[20] = {0};
	UCHAR8 fourth_apikey_get[20] = {0};
	UCHAR8 fourth_send_apikey_cmd_buf[50];
  UCHAR8 fourth_apikey_write_flash_addr[20] = "1fff80d4";    //api_key：1fff80c8-1fff80d7    建议1fff80c8  1fff80cc  1fff80d0  1fff80d4

	TRACE_WP( "at_cmd_extern_OTPburnmode_fourth_write_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 12; j < 16; j++)
	{
		fourth_apikey_buf[15-j] = system_run_ram.dev_work_state.write_apikey[j];
	}
	TRACE_WP( "converted fourth apikey:\r\n");
	for(m = 0; m < 4; m++)
	{
		TRACE_WP( "%02x\r\n",fourth_apikey_buf[m]);
	}
	TRACE_WP( "---------\r\n");
	
	hex_to_asciistring(fourth_apikey_buf, 4, fourth_apikey_get);
	printf( "fourth_apikey_get_buf: %s\r\n",fourth_apikey_get);
	TRACE_WP( "---------\r\n");
	
	memset(fourth_send_apikey_cmd_buf,0,50);
	strcpy(fourth_send_apikey_cmd_buf, "write");
	strcat(fourth_send_apikey_cmd_buf, fourth_apikey_write_flash_addr);
	strcat(fourth_send_apikey_cmd_buf, " ");
	strcat(fourth_send_apikey_cmd_buf, fourth_apikey_get);   ////system_run_ram.dev_work_state.write_apikey[k]--->apikey[20]
	strcat(fourth_send_apikey_cmd_buf, "\0");
	
	for(k = 0 ; k < 22 ; k++)
	{
		TRACE_WP("%c ",fourth_send_apikey_cmd_buf[k]);
	}	
	TRACE_WP("\r\n***********\r\n");
	TRACE_WP( "fourth_send_apikey_cmd_buf: %s\r\n",fourth_send_apikey_cmd_buf);
	us_nop_delay(10000);

	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(fourth_send_apikey_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_fourth_write_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_frist_check_apikey()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 frist_send_apikey_check_cmd[50];
	UCHAR8 frist_apikey_check_flash_addr[20] = "1fff80c8"; 

	TRACE_WP( "at_cmd_extern_OTPburnmode_frist_check_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(frist_send_apikey_check_cmd,0,50);
	strcpy(frist_send_apikey_check_cmd, "rdreg");
	strcat(frist_send_apikey_check_cmd, frist_apikey_check_flash_addr);
	strcat(frist_send_apikey_check_cmd, "\0");
	
	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",frist_send_apikey_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "frist_send_apikey_check_cmd: %s\r\n",frist_send_apikey_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(frist_send_apikey_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 for(j = 9; j > 2; j -= 2)
				 {
					 system_run_ram.burn_check_information.be_check_apikey[9 - j] = g_at_analysis.at_buf[j];
					 system_run_ram.burn_check_information.be_check_apikey[10 - j] = g_at_analysis.at_buf[j + 1];
				 }
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_second_check_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						system_run_ram.at_bl_chip_fail_tick = 0;
						system_run_ram.OTPmode_work_fail_tick = 0;
						system_run_ram.dev_work_state.check_apikey_sign = 1;
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_frist_check_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_second_check_apikey()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 second_send_apikey_check_cmd[50];
	UCHAR8 second_apikey_check_flash_addr[20] = "1fff80cc"; 

	TRACE_WP( "at_cmd_extern_OTPburnmode_second_check_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(second_send_apikey_check_cmd,0,50);
	strcpy(second_send_apikey_check_cmd, "rdreg");
	strcat(second_send_apikey_check_cmd, second_apikey_check_flash_addr);
	strcat(second_send_apikey_check_cmd, "\0");
	
	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",second_send_apikey_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "second_send_apikey_check_cmd: %s\r\n",second_send_apikey_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(second_send_apikey_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 for(j = 9; j > 2; j -= 2)
				 {
					 system_run_ram.burn_check_information.be_check_apikey[17 - j] = g_at_analysis.at_buf[j];
					 system_run_ram.burn_check_information.be_check_apikey[18 - j] = g_at_analysis.at_buf[j + 1];
				 }
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_third_check_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_second_check_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_third_check_apikey()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 third_send_apikey_check_cmd[50];
	UCHAR8 third_apikey_check_flash_addr[20] = "1fff80d0"; 

	TRACE_WP( "at_cmd_extern_OTPburnmode_third_check_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(third_send_apikey_check_cmd,0,50);
	strcpy(third_send_apikey_check_cmd, "rdreg");
	strcat(third_send_apikey_check_cmd, third_apikey_check_flash_addr);
	strcat(third_send_apikey_check_cmd, "\0");
	
	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",third_send_apikey_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "third_send_apikey_check_cmd: %s\r\n",third_send_apikey_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(third_send_apikey_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 for(j = 9; j > 2; j -= 2)
				 {
					 system_run_ram.burn_check_information.be_check_apikey[25 - j] = g_at_analysis.at_buf[j];
					 system_run_ram.burn_check_information.be_check_apikey[26 - j] = g_at_analysis.at_buf[j + 1];
				 }
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_fourth_check_apikey();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_third_check_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_fourth_check_apikey()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 fourth_send_apikey_check_cmd[50];
	UCHAR8 fourth_apikey_check_flash_addr[20] = "1fff80d4"; 

	TRACE_WP( "at_cmd_extern_OTPburnmode_fourth_check_apikey\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(fourth_send_apikey_check_cmd,0,50);
	strcpy(fourth_send_apikey_check_cmd, "rdreg");
	strcat(fourth_send_apikey_check_cmd, fourth_apikey_check_flash_addr);
	strcat(fourth_send_apikey_check_cmd, "\0");
	
	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",fourth_send_apikey_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "fourth_send_apikey_check_cmd: %s\r\n",fourth_send_apikey_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(fourth_send_apikey_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 for(j = 9; j > 2; j -= 2)
				 {
					 system_run_ram.burn_check_information.be_check_apikey[33 - j] = g_at_analysis.at_buf[j];
					 system_run_ram.burn_check_information.be_check_apikey[34 - j] = g_at_analysis.at_buf[j + 1];
				 }
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_fourth_check_apikey_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_check_deviceid()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 send_devideid_check_cmd[50];
	UCHAR8 deviceid_check_flash_addr[20] = "1fff80e8"; 

	TRACE_WP( "at_cmd_extern_OTPburnmode_check_deviceid\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(send_devideid_check_cmd,0,50);
	strcpy(send_devideid_check_cmd, "rdreg");
	strcat(send_devideid_check_cmd, deviceid_check_flash_addr);
	strcat(send_devideid_check_cmd, "\0");
	
	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",send_devideid_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "send_devideid_check_cmd: %s\r\n",send_devideid_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_devideid_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 for(j = 9; j > 2; j-=2)
				 {
					 system_run_ram.burn_check_information.be_check_deviceid[9 - j] = g_at_analysis.at_buf[j];
					 system_run_ram.burn_check_information.be_check_deviceid[10 - j] = g_at_analysis.at_buf[j + 1];
				 }
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 system_run_ram.OTPmode_work_fail_tick = 0;
				 system_run_ram.at_bl_chip_fail_tick = 0;
				
				 ret = at_cmd_extern_OTPburnmode_continue_check_deviceid();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						system_run_ram.at_bl_chip_fail_tick = 0;
						system_run_ram.OTPmode_work_fail_tick = 0;
						system_run_ram.dev_work_state.check_deviceid_sign = 1;
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_check_deviceid_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_continue_check_deviceid( void )
{
	int i,j,k;
	int times;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 send_continue_devideid_check_cmd[50];
	UCHAR8 continue_deviceid_check_flash_addr[20] = "1fff80ec";     //device_id：1fff80e8-1fff80ef   建议1fff80e8  1fff80ec

	TRACE_WP( "at_cmd_extern_OTPburnmode_continue_check_deviceid\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	memset(send_continue_devideid_check_cmd,0,50);
	strcpy(send_continue_devideid_check_cmd, "rdreg");
	strcat(send_continue_devideid_check_cmd, continue_deviceid_check_flash_addr);
	strcat(send_continue_devideid_check_cmd, "\0");

	for(k = 0 ; k < 13 ; k++)
	{
		TRACE_WP("%c ",send_continue_devideid_check_cmd[k]);
	}	
	TRACE_WP("\r\n");
	TRACE_WP( "send_continue_devideid_check_cmd: %s\r\n",send_continue_devideid_check_cmd);
	us_nop_delay(10000);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_continue_devideid_check_cmd);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf);
				 system_run_ram.burn_check_information.be_check_deviceid[8] = g_at_analysis.at_buf[9];
				 system_run_ram.burn_check_information.be_check_deviceid[9] = g_at_analysis.at_buf[10];
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_continue_check_deviceid_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240815		    V1.0 			        Leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_OTPburnmode_compare_check_result()
{
	 int i,j,m,n;
	 UCHAR8 ret;
	 UCHAR8 compare_apikey_flag = 0;
	 UCHAR8 compare_deviceid_flag = 0;
 	 char deviceid_compare_buf[20];
	 char apikey_compare_buf[64];
	 
	 TRACE_WP( "at_cmd_extern_OTPburnmode_compare_check_result\r\n");
	
	 hex_to_asciistring(system_run_ram.dev_work_state.write_apikey, 16, apikey_compare_buf);
	 hex_to_asciistring(system_run_ram.dev_work_state.write_license, 5, deviceid_compare_buf);
	
	 for(i = 0; i < 32; i++)
	 {
		 if(system_run_ram.burn_check_information.be_check_apikey[i] == apikey_compare_buf[i])
		 {
			 if(i == 31)
			 {
				 compare_apikey_flag = 1;
				 TRACE_WP("apikey_compare_pass\r\n");
			 }
		 }
		 else
		 {
			 TRACE_WP("erorr_apikey_NO.%d\r\n",i);
			 TRACE_WP("erorr_be_check_apikey = %c\r\n",system_run_ram.burn_check_information.be_check_apikey[i]);
			 TRACE_WP("erorr_write_apikey = %c\r\n",apikey_compare_buf[i]);
			 TRACE_WP("****************\r\n");
		 }
	 }
	 for(j = 0; j < 10; j++)
	 {
		 if(system_run_ram.burn_check_information.be_check_deviceid[j] == deviceid_compare_buf[j])
		 {
			 if(j == 9)
			 {
				 compare_deviceid_flag = 1;
				 TRACE_WP("deviceid_compare_pass\r\n");
			 }
		 }
		 else
		 {
			 TRACE_WP("erorr_deviceid_NO.%d\r\n",j);
			 TRACE_WP("erorr_be_check_deviceid = %c\r\n",system_run_ram.burn_check_information.be_check_deviceid[j]);
			 TRACE_WP("erorr_write_license = %c\r\n",deviceid_compare_buf[j]);
			 TRACE_WP("****************\r\n");
		 }
	 }
	 
	 if( (compare_apikey_flag == 1) && (compare_deviceid_flag == 1) )
	 {
		  TRACE_WP("compare_check_result_pass\r\n");
		  ret = at_cmd_extern_write_dev_send_data_info(now_license_used_index);
		  if( ret == RETURN_SUCCESS )
		  {
			   TRACE_WP("[AT]Success Write data info %d\r\n",now_license_used_index);
			   system_run_ram.dev_work_state.compare_result_sign = 1;
			   g_at_analysis.at_len = 0;	
			   uart_fifo_extern_clear_fifo();
			   return RETURN_SUCCESS;
		  }
	 }
	 else
	 {
		  TRACE_WP("compare_check_result_fail\r\n");
			at_cmd_extern_find_cmd_error();
		  return RETURN_ERROR;
	 }
}

/************************************************************************************************
* ���������� 	
* ���������   	
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_check_license( void )
{
	int i,k;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 *p_read_license = system_run_ram.dev_work_state.read_license;
	UCHAR8 *p_write_licesne =  system_run_ram.dev_work_state.write_license;

	system_run_ram.dev_work_state.pow_check_license_sign = 0;
	at_cmd_extern_tx_string("at_cmd_extern_check_license\r\n");
	TRACE_WP("at_cmd_extern_check_license\r\n");
	uart_extern_burn_and_at_uart_close();
	EXTERNAL_POWER_OFF;
	ms_nop_delay(200);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_CMD_BAUD );
	EXTERNAL_POWER_ON;
	uart_fifo_extern_clear_fifo();
	isp_cmd_extern_clear_g_isp_analysis();
	us_nop_delay(10000);

	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}

			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();	
			// Э�����
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( system_run_ram.dev_work_state.pow_check_license_sign == 1 )
			{
				for(k = 0; k < 5 ;k++)
				{
					printf("read :%02x   write: %02x\r\n",p_read_license[k],p_write_licesne[k]);
					if(p_read_license[k] != p_write_licesne[k])	
					{
						break;
					}
				}

				if ( k >= 5 )
				{
					ret = at_cmd_extern_write_dev_send_data_info(now_license_used_index);
					if( ret == RETURN_SUCCESS )
					{
						TRACE_WP("[AT]Success Write data info %d\r\n",now_license_used_index);
						system_run_ram.dev_work_state.check_license  = 1;
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
					}
					else
					{
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
					}	
				}
				else
				{
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		us_nop_delay(50000);
	}

	// ָ�ʱ
	TRACE_WP("[AT]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
// Header:
// File Name: 
// Author:
// Date:
*  ----------------------------------------------------------------------------
* 20240809		    V1.2 			        leo		    ����
**************************************************************************************************/
UCHAR8 at_cmd_extern_into_OTPburnmode()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret = 0;
	UCHAR8 dat;
	UCHAR8 OTPburn_cmd_buf[6] = { 0x55,0x58,0x54,0x44,0x57,0x55 };
	UCHAR8 uarts_send_buf[20] = "uarts115200";

	TRACE_WP("*********************************************************\r\n");
	TRACE_WP("at_cmd_extern_into_OTPburnmode\r\n");
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();

	uart_extern_burn_and_at_uart_close();
	ms_nop_delay(50);
	uart_extern_burn_and_at_uart_init( BURN_AND_AT_OTPBURN_BAUD );
	dma1_usart1_init((u32)OTPburn_cmd_buf,(sizeof(OTPburn_cmd_buf) + 2));

	for(times = 0; times < 3; times++)
	{
		for( i = 0; i < 10; i++)
		{
			dma1_usart1_tx_data(OTPburn_cmd_buf,6,(sizeof(OTPburn_cmd_buf) + 2));
			if(i == 7)
			{
				EXTERNAL_POWER_OFF;
				ms_nop_delay(50);
				EXTERNAL_POWER_ON;
			}
			ms_nop_delay(20);
		}
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("cmd>>:") ) )
			{
				 TRACE_WP("\r\nentre_OTPburnmode_OK\r\n");
				 system_run_ram.dev_work_state.in_OTPburnmode_sign = 1;
				
				 TRACE_WP("***change_baudrate***\r\n");
				 TRACE_WP( "uarts_send_buf: %s\r\n",uarts_send_buf );
				 ms_nop_delay(50);
				 at_cmd_extern_tx_string(uarts_send_buf);
				 ms_nop_delay(50);
				 at_cmd_extern_tx_string(uarts_send_buf);
				
				 uart_extern_burn_and_at_uart_close();
				 ms_nop_delay(50);
				 uart_extern_burn_and_at_uart_init( BURN_AND_AT_BURN_BAUD );
				
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_SUCCESS;
			}
			else
			{
				 TRACE_WP("[OTPburnmode]ACK cmd ERROR len:%d::%s\r\n", g_at_analysis.at_len, g_at_analysis.at_buf);
				 at_cmd_extern_OTPmode_find_cmd_fail();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
	}
	TRACE_WP("Entre OTPmode fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_RF_into_OTPburnmode()
{
	int i,j,k;
	int times = 0;
	UCHAR8 ret = 0;
	UCHAR8 dat;
	UCHAR8 RF_OTPburn_cmd_buf[6] = { 0x55,0x58,0x54,0x44,0x57,0x55 };
	UCHAR8 uarts_send_buf[20] = "uarts115200";

	TRACE_WP("at_cmd_extern_RF_into_OTPburnmode\r\n");
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();

	uart3_extern_burn_and_at_uart3_close();
	ms_nop_delay(50);
	uart3_extern_burn_and_at_uart3_init( BURN_AND_RF_OTPBURN_BAUD );
	dma2_usart3_init((u32)RF_OTPburn_cmd_buf,(sizeof(RF_OTPburn_cmd_buf) + 2));

	for(times = 0; times < 3; times++)
	{
		for( i = 0; i < 10; i++)
		{
			dma2_usart3_tx_data(RF_OTPburn_cmd_buf,6,(sizeof(RF_OTPburn_cmd_buf) + 2));
			if(i == 7)
			{
				EXTERNAL_RF_POWER_OFF;
				ms_nop_delay(50);
				EXTERNAL_RF_POWER_ON;
			}
			ms_nop_delay(20);
		}
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("cmd>>:") ) )
			{
				 TRACE_WP("\r\nentre_RF_OTPburnmode_OK\r\n");
				 //system_run_ram.dev_work_state.in_OTPburnmode_sign = 1;
				
				 TRACE_WP("***change_baudrate***\r\n");
				 TRACE_WP( "uarts_send_buf: %s\r\n",uarts_send_buf );
				 ms_nop_delay(50);
				 at_RF_extern_tx_string(uarts_send_buf);
				 ms_nop_delay(50);
				 at_RF_extern_tx_string(uarts_send_buf);
				
				 uart3_extern_burn_and_at_uart3_close();
				 ms_nop_delay(50);
				 uart3_extern_burn_and_at_uart3_init( BURN_AND_RF_BAUD );
				
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_SUCCESS;
			}
			else
			{
				 TRACE_WP("[OTPburnmode]ACK cmd ERROR len:%d::%s\r\n", g_at_analysis.at_len, g_at_analysis.at_buf);
				 at_cmd_extern_OTPmode_find_cmd_fail();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
	}
	TRACE_WP("Entre RF OTPmode fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 storage_flash_data_buf[28672];
UINT32 data_long = 0;

UCHAR8 at_cmd_extern_OTPburnmode_get_flash_data( void )
{
	int i,j,k;

	UINT32 write_addr;
	int m = 4096;
	static int n;
	
	TRACE_WP( "at_cmd_extern_OTPburnmode_get_flash_data\r\n");
	
	// 读取数据
	write_addr = system_run_ram.chip_burn_state.eflash_curr_pack_count * 4096;
	burn_storage_flash_extern_w25q_read(storage_flash_w25q_buf, write_addr , 4096);
	
	
	for(i = 0 + (m * n); i < (n + 1) * 4096; i++)
	{
		storage_flash_data_buf[i] = storage_flash_w25q_buf[i - (m * n)];
	}
	
	if( (write_addr + 4096) > system_run_ram.bl_eflash_compress_file_len )
	{
		TRACE_WP("total_recvive_data: %d\r\n", sizeof(storage_flash_data_buf));
		for(k = system_run_ram.chip_burn_state.eflash_curr_pack_count * 4096; k < 4096 * (system_run_ram.chip_burn_state.eflash_curr_pack_count+1); k++)
		{
			if((storage_flash_data_buf[k - 4] == 0x00) && (storage_flash_data_buf[k - 3] == 0x00) && (storage_flash_data_buf[k - 2] == 0x00) && (storage_flash_data_buf[k - 1] == 0x00) && (storage_flash_data_buf[k] == 0xff))
			{
				data_long = k;
				TRACE_WP("firmware_total_data: %d\r\n", data_long); 
				
				system_run_ram.dev_work_state.get_flash_data_sign = 1;
				n = 0;
				if(k == (system_run_ram.chip_burn_state.eflash_curr_pack_count * 4096))
				{
					system_run_ram.chip_burn_state.eflash_curr_pack_count -= 1;
				}
				break;
			}
		}
	}
	else
	{
		system_run_ram.chip_burn_state.eflash_curr_pack_count++;
		n++;
	}
}

UCHAR8 Initial_index = 0xc0;  //烧录序号
UINT32 Initial_address;       //烧录地址
UINT32 First_Initial_address = 0x1fff8020;   //第一部分烧录地址
UINT32 Second_Initial_address = 0x1fff8100;   //第二部分烧录地址
UCHAR8 checksum[10];                //发送数据累加和
UINT32 data_bag_num = 0;          //包发送次数
UINT32 Complete_package_num = 0;  //完整包个数
UINT32 Incomplete_package_number = 0;  //最后一个包大小
UCHAR8 Incremental_hex_number[5] = "1000";  //发送的包size

UCHAR8 at_cmd_extern_OTPburnmode_third_burn_write( void )
{
	int i;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	
	TRACE_WP( "at_cmd_extern_OTPburnmode_third_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	for(times = 0; times < 1; times++)
	{
		at_cmd_extern_tx_string(checksum);
		ms_nop_delay(1000);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_third_burn_write_fail, Try Again\r\n");
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_second_burn_write( void )
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 continue_send_continue_devideid_cmd_buf[100] = {0};
	UCHAR8 send_continue_devideid_cmd_buf[100];
	UCHAR8 continue_data_get[40];
  UINT32 second_checksum_len = 0;		
	int recvive_zero_flag = 0;
	UINT32 cumulative_sum = 0;
	UINT32 cumulative_sum_result = 0;
	UCHAR8 *endptr;

	TRACE_WP( "at_cmd_extern_OTPburnmode_second_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	memset(checksum, 0 , sizeof(checksum));
	g_at_analysis.at_len = 0;	

	for(i = 0; i < 32; i++)
	{
		continue_data_get[i] = storage_flash_data_buf[i];
	}

	for(j = 0; j < 32; j++)
	{
		cumulative_sum += continue_data_get[j];
	}
	
	for(times = 0; times < 1; times++)
	{
		at_cmd_extern_tx_cmd(continue_data_get,32);
		ms_nop_delay(1000);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("checksum is:") ) )
			{
				 for(k = 15; k < g_at_analysis.at_len; k++)
				 {
					 if((g_at_analysis.at_buf[k] != '0')||(recvive_zero_flag == 1))
					 {
						  recvive_zero_flag = 1;
						  checksum[second_checksum_len++] = g_at_analysis.at_buf[k];
					 }
				 }
				 TRACE_WP("[AT]checksum-->%s \r\n", checksum);
				 
				 cumulative_sum_result = strtol(checksum, &endptr, 16);
				 if(cumulative_sum_result == cumulative_sum)
				 {
					 TRACE_WP( "data_cumulative_sum_check_SUCCESS\r\n");
				 }
				 else
				 {
					 TRACE_WP( "data_cumulative_sum_check_FAILURE\r\n");
					 g_at_analysis.at_len = 0;	
				 	 uart_fifo_extern_clear_fifo();
					 return RETURN_ERROR;
				 }
				 
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				
				 ret = at_cmd_extern_OTPburnmode_third_burn_write();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_second_burn_write_fail, Try Again\r\n");
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_first_burn_write( void )
{
  int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 send_devideid_cmd_buf[100];
  UCHAR8 First_Initial_address_str[20]; 
	UCHAR8 First_Initial_index_str[10];
	
	TRACE_WP("*********************************************************\r\n");
	TRACE_WP("at_cmd_extern_OTPburnmode_first_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

	Initial_address = First_Initial_address;
	sprintf(First_Initial_index_str, "%X", Initial_index);
	sprintf(First_Initial_address_str, "%X", Initial_address);
	
	memset(send_devideid_cmd_buf,0,100);
	strcat(send_devideid_cmd_buf, "cpbin");
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, First_Initial_index_str);
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, First_Initial_address_str);
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, "20");
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, First_Initial_address_str);
	strcat(send_devideid_cmd_buf, "\0");
	
	TRACE_WP( "send_first_burn_write_buf: %s\r\n",send_devideid_cmd_buf);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_devideid_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("by hex mode") ) )
			{
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				
				 ret = at_cmd_extern_OTPburnmode_second_burn_write();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						system_run_ram.dev_work_state.first_burn_sign = 1;
					 	Initial_index++;
					 	Complete_package_num = (data_long - 32) / 4096;
						Incomplete_package_number = (data_long - 32) % 4096;
					  TRACE_WP("[AT]Complete_package_num(4096)-->%d \r\n", Complete_package_num);
					  TRACE_WP("[AT]Incomplete_package_number-->%d \r\n", Incomplete_package_number);
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_first_burn_write_fail, Try Again\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_continue_third_burn_write()
{
	int i;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	
	TRACE_WP( "at_cmd_extern_OTPburnmode_continue_third_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	
	
	for(times = 0; times < 1; times++)
	{
		at_cmd_extern_tx_string(checksum);
		ms_nop_delay(1000);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_continue_third_burn_write_fail, Try Again\r\n");
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_continue_second_burn_write(void)
{
	int i,j,k,m;
	static int n = 0;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 continue_send_continue_devideid_cmd_buf[100] = {0};
	UCHAR8 send_continue_devideid_cmd_buf[100];
	UCHAR8 continue_data_get[5000];
	UINT32 firist_checksum_len = 0;
	int continue_recvive_zero_flag = 0;
	UINT32 continue_cumulative_sum = 0;
	UINT32 continue_cumulative_sum_result = 0;
	UCHAR8 *continue_endptr;
		
	TRACE_WP( "at_cmd_extern_OTPburnmode_continue_second_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	memset(checksum, 0 , sizeof(checksum));
	memset(continue_data_get, 0 , sizeof(continue_data_get));
	g_at_analysis.at_len = 0;	

	if(n < Complete_package_num)
	{
		for(i = 32 + (4096 * n); i < 32 + (4096 * (n + 1)); i++)
		{
			continue_data_get[i - (32 + (4096 * n))] = storage_flash_data_buf[i];
		}
		
		for(j = 0; j < 4096; j++)
		{
			continue_cumulative_sum += continue_data_get[j];
		}
	}
	else
	{
		for(k = 32 + (4096 * n); k < data_long; k++)
		{
			continue_data_get[k - (32 + (4096 * n))] = storage_flash_data_buf[k];
		}

		for(m = 0; m < Incomplete_package_number; m++)
		{
			continue_cumulative_sum += continue_data_get[m];
		}
	}
	
	for(times = 0; times < 1; times++)
	{
		if(n < Complete_package_num)
		{
			at_cmd_extern_tx_cmd(continue_data_get,4096);
		}
		else
		{
			at_cmd_extern_tx_cmd(continue_data_get,Incomplete_package_number);
		}
		ms_nop_delay(1300);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("checksum is:") ) )
			{
				 for(k = 15; k < g_at_analysis.at_len; k++)
				 {
					 if(((g_at_analysis.at_buf[k] != '0')||(continue_recvive_zero_flag == 1)) && (data_bag_num < Complete_package_num))
					 {
						  continue_recvive_zero_flag = 1;
						  checksum[firist_checksum_len++] = g_at_analysis.at_buf[k];
					 }
					 
					 if(data_bag_num >= Complete_package_num)
					 {
						  checksum[firist_checksum_len++] = g_at_analysis.at_buf[k];
					 }
					}
				 TRACE_WP("[AT]checksum-->%s \r\n", checksum);

				 continue_cumulative_sum_result = strtol(checksum, &continue_endptr, 16);
				 if(continue_cumulative_sum_result == continue_cumulative_sum)
				 {
					 TRACE_WP( "continue_data_cumulative_sum_check_SUCCESS\r\n");
				 }
				 else
				 {
					 TRACE_WP( "continue_data_cumulative_sum_check_FAILURE\r\n");
					 g_at_analysis.at_len = 0;	
				 	 uart_fifo_extern_clear_fifo();
					 return RETURN_ERROR;
				 }
					 
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				
				 ret = at_cmd_extern_OTPburnmode_continue_third_burn_write();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
					  n++;
						if(n >= (Complete_package_num + 1))
						{
							 n = 0;
						}
						return RETURN_SUCCESS;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_continue_second_burn_write_fail, Try Again\r\n");
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_continue_first_burn_write(void)
{
  int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 send_devideid_cmd_buf[100];
  UCHAR8 Second_Initial_address_str[20]; 
	UCHAR8 Second_Initial_index_str[10];
	UCHAR8 remaining_hex_number[5]; 
	
	TRACE_WP("*********************************************************\r\n");
	TRACE_WP("at_cmd_extern_OTPburnmode_continue_first_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	memset(remaining_hex_number, 0 , sizeof(remaining_hex_number));
	g_at_analysis.at_len = 0;	
	
	Initial_address = Second_Initial_address;
	sprintf(Second_Initial_index_str, "%X", Initial_index);
	sprintf(Second_Initial_address_str, "%X", Initial_address);
	
	sprintf(remaining_hex_number, "%X", Incomplete_package_number);
	TRACE_WP("remaining_hex_number: %s<--->Incomplete_package_number: %d\r\n", remaining_hex_number, Incomplete_package_number);
	
	memset(send_devideid_cmd_buf,0,100);
	strcat(send_devideid_cmd_buf, "cpbin");
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, Second_Initial_index_str);
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, Second_Initial_address_str);
	strcat(send_devideid_cmd_buf, " ");
	if(data_bag_num >= Complete_package_num) 
	{
		 strcat(send_devideid_cmd_buf, remaining_hex_number);
	}
	else
	{
		 strcat(send_devideid_cmd_buf, Incremental_hex_number);
	}
	strcat(send_devideid_cmd_buf, " ");
	strcat(send_devideid_cmd_buf, Second_Initial_address_str);
	strcat(send_devideid_cmd_buf, "\0");
	
	TRACE_WP( "send_first_burn_write_buf: %s\r\n",send_devideid_cmd_buf);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_devideid_cmd_buf);
		ms_nop_delay(30);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("by hex mode") ) )
			{
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				
				 ret = at_cmd_extern_OTPburnmode_continue_second_burn_write();
				 if( ret == RETURN_SUCCESS )
				 {
					 	g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
					  data_bag_num++;
					  Initial_index++;
						Second_Initial_address += 0x1000;
						if(data_bag_num == (Complete_package_num + 1)) 							
					  {
							TRACE_WP("send end --> total: %d \r\n", data_bag_num);
							system_run_ram.dev_work_state.second_burn_sign = 1;
							
							uart_fifo_extern_clear_fifo();
							memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
							g_at_analysis.at_len = 0;	
							
							EXTERNAL_POWER_OFF;
							ms_nop_delay(50);
							EXTERNAL_POWER_ON;
							ms_nop_delay(120);
							
							TRACE_WP("*********************************************************\r\n");
							TRACE_WP("at_cmd_extern_OTPburnmode_check_sign_after_burn\r\n");
							
							return RETURN_SUCCESS;
					  }
						return RETURN_ERROR;
				 }
				 else
				 {
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
						at_cmd_extern_find_cmd_error();
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						return RETURN_ERROR;
				 }
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_continue_first_burn_write_fail, Try Again\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_final_second_burn_write(void)
{
	int i,j,k,m;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	UCHAR8 rollcode_get[20] = {0};
	UCHAR8 rollcode_get_buf[20] = {0};
	UCHAR8 send_continue_rollcode_cmd_buf[30];
	UCHAR8 continue_rollcode_write_flash_addr[20] = "1fff80c4";

	TRACE_WP( "at_cmd_extern_OTPburnmode_final_second_burn_write\r\n");
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	g_at_analysis.at_len = 0;	

  for(j = 0; j < 2; j++)
	{
		rollcode_get_buf[1-j] = storage_flash_roll_code_buf[j];
	}
	
	hex_to_asciistring(rollcode_get_buf, 2, rollcode_get);

	memset(send_continue_rollcode_cmd_buf,0,30);
	strcpy(send_continue_rollcode_cmd_buf, "write");
	strcat(send_continue_rollcode_cmd_buf, continue_rollcode_write_flash_addr);
	strcat(send_continue_rollcode_cmd_buf, " ");
	strcat(send_continue_rollcode_cmd_buf, rollcode_get);
	strcat(send_continue_rollcode_cmd_buf, "\0");
	
	TRACE_WP( "send_continue_rollcode_cmd_buf: %s\r\n",send_continue_rollcode_cmd_buf);
	
	for(times = 0; times < 3; times++)
	{
		at_cmd_extern_tx_string(send_continue_rollcode_cmd_buf);
		ms_nop_delay(20);
		
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret  );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;
				 return RETURN_SUCCESS;
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT2]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT2]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(50);
	}
	TRACE_WP("OTPburnmode_final_second_burn_write_fail, Try Again\r\n");
	at_cmd_extern_OTPmode_find_cmd_fail();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_final_first_burn_write( void )
{
	int i,j,k,m,n,p,x,y;
	int times = 0;
	UCHAR8 ret;
	UCHAR8 dat;
	//UINT32 write_addr;
	static int rollcode_index = 0;
	UCHAR8 rollcode_write_flash_addr[20] = "1fff80c0"; 
	UCHAR8 send_rollcode_cmd_buf[30];
	UCHAR8 rollcode_get[20] = {0};
	UCHAR8 rollcode_get_buf[20] = {0};
  UINT32 hex_result;  // 用于存储最终的结果
	UCHAR8 storage_flash_roll_code_flag[2] = {0x01};
	static UCHAR8 eflash_curr_pack_count = 3;

		// 读取数据
	//write_addr = (system_run_ram.chip_burn_state.eflash_curr_pack_count) * 4096;
	burn_storage_flash_extern_w25q_read(storage_flash_roll_code_buf, (((system_run_ram.chip_burn_state.eflash_curr_pack_count+2) * 4096)+rollcode_index), 7);
	
	if(storage_flash_roll_code_buf[6] == 0xFF)
	{
		TRACE_WP("at_cmd_extern_OTPburnmode_final_first_burn_write\r\n");
		for(i = 2; i < 6; i++)
		{
			system_run_ram.burn_rollcode_information.roll_code_buf[i-2] = storage_flash_roll_code_buf[i];
		}
		
		for (m = 0; m < 4; m++) 
		{
			hex_result = (hex_result << 8) | system_run_ram.burn_rollcode_information.roll_code_buf[m];
		}
		// 打印结果
		TRACE_WP("Hex_result:0x%x\r\n", hex_result);
		
		for(x = 2; x < 6; x++)
		{
			rollcode_get_buf[5 - x] = storage_flash_roll_code_buf[x];
		}
		hex_to_asciistring(rollcode_get_buf, 4, rollcode_get);
		
		memset(send_rollcode_cmd_buf,0,30);
		strcpy(send_rollcode_cmd_buf, "write");
		strcat(send_rollcode_cmd_buf, rollcode_write_flash_addr);
		strcat(send_rollcode_cmd_buf, " ");
		strcat(send_rollcode_cmd_buf, rollcode_get);
		strcat(send_rollcode_cmd_buf, "\0");
		
		TRACE_WP( "send_rollcode_cmd_buf: %s\r\n",send_rollcode_cmd_buf);
		
		for(times = 0; times < 3; times++)
		{
			at_cmd_extern_tx_string(send_rollcode_cmd_buf);
			ms_nop_delay(20);
			
			if(0 != uart_fifo_extern_get_fifo_count())
			{
				for(i = 0; i < 100; i++)
				{
					 dat = uart_fifo_extern_get_rx_dat();
					 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
				}
				TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret );
				
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
				{
					 ret = at_cmd_extern_OTPburnmode_final_second_burn_write();
					 if( ret == RETURN_SUCCESS )
					 {			
						 hex_result++;
						 TRACE_WP("[next]%x\r\n", hex_result);
						 for (n = 5; n >= 2; n--) 
						 {
								storage_flash_roll_code_buf[n] = hex_result & 0xFF; 
								hex_result >>= 8; 
						 }
						 for(p = 0; p < 6; p++)
						 {
								TRACE_WP("%x ", storage_flash_roll_code_buf[p]);
						 }
						 TRACE_WP( "\r\n");
						 burn_storage_flash_extern_w25q_write(storage_flash_roll_code_flag, (((system_run_ram.chip_burn_state.eflash_curr_pack_count+2) * 4096)+rollcode_index+6), 1);
						 if(rollcode_index + 7 > 4096)
						 {
							 burn_storage_flash_extern_w25q_write(storage_flash_roll_code_buf, ((system_run_ram.chip_burn_state.eflash_curr_pack_count+3) * 4096), 6);
						 }
						 else
						 {
							 burn_storage_flash_extern_w25q_write(storage_flash_roll_code_buf, (((system_run_ram.chip_burn_state.eflash_curr_pack_count+2) * 4096)+rollcode_index+7), 6);
						 }
						 hex_result = 0;
						 system_run_ram.dev_work_state.final_burn_sign = 0;
						 system_run_ram.dev_work_state.check_rollcode_work_sign = 1;
						 system_run_ram.dev_work_state.rollcode_check_sign = 1;
						 TRACE_WP("at_cmd_extern_OTPburnmode_burn_rollcode_check\r\n");
						 EXTERNAL_POWER_OFF;
						 ms_nop_delay(50);
						 EXTERNAL_POWER_ON;
						 ms_nop_delay(120);
						 return RETURN_SUCCESS;
					 }
					 else
					 {
							TRACE_WP("[AT1]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
							at_cmd_extern_find_cmd_error();
							g_at_analysis.at_len = 0;	
							uart_fifo_extern_clear_fifo();
							return RETURN_ERROR;
					 }
				}
				else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
				{
					 TRACE_WP("[AT1]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					 at_cmd_extern_find_cmd_error();
					 uart_fifo_extern_clear_fifo();
					 g_at_analysis.at_len = 0;	
					 return RETURN_ERROR;
				}
				else
				{
					 // 协议处理完成后必须清零解析数据包长度
					 TRACE_WP("[AT1]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					 at_cmd_extern_find_cmd_error();
					 g_at_analysis.at_len = 0;	
					 uart_fifo_extern_clear_fifo();
					 return RETURN_ERROR;
				}
			}
			ms_nop_delay(50);
		}
		TRACE_WP("OTPburnmode_final_first_burn_write_fail, Try Again\r\n");
		at_cmd_extern_find_cmd_time_out();
		g_at_analysis.at_len = 0;	
		uart_fifo_extern_clear_fifo();
		return RETURN_ERROR;
	}
	else
	{
		rollcode_index += 7;
		if(rollcode_index > 4096)
		{
			rollcode_index = 0;
			system_run_ram.chip_burn_state.eflash_curr_pack_count++;
		}
		memset(storage_flash_roll_code_buf, 0 , sizeof(storage_flash_roll_code_buf));
		return RETURN_ERROR;
	}
}

UCHAR8 at_cmd_extern_OTPburnmode_read_ahead_rollcode( void )
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i;
	UCHAR8 send_cmd_buf[6] = {0xAA,0x55,0x01,0x05,0x00,0x06};
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));

	TRACE_WP("at_cmd_extern_OTPburnmode_read_ahead_rollcode\r\n");
	at_cmd_extern_tx_cmd(send_cmd_buf,6);
	us_nop_delay(1000);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}
			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();
			ret = at_cmd_extern_analysis_uart_fifo_hex_cmd(dat);
			if(ret == 1)
			{
				if( (g_at_analysis.at_buf[2] == 0x01) && (g_at_analysis.at_buf[3] == 0x05 ) )
				{
					if((g_at_analysis.at_buf[5] == 0xFF) && (g_at_analysis.at_buf[6] == 0xFF )&&(g_at_analysis.at_buf[7] == 0xFF) && (g_at_analysis.at_buf[8] == 0xFF )&&(g_at_analysis.at_buf[9] == 0xFF) && (g_at_analysis.at_buf[10] == 0xFF))
					{
						TRACE_WP("Prepare to burn rolling code\r\n");
						system_run_ram.dev_work_state.read_ahead_rollcode_sign = 0;
						system_run_ram.dev_work_state.final_burn_sign = 1;
						system_run_ram.dev_work_state.in_OTPburnmode_sign = 0;
						return RETURN_ERROR;	
					}
					else
					{
						TRACE_WP("GUN MA: ");
						for(i = 0 ; i < 6 ; i++)
						{
							TRACE_WP("%02X ",g_at_analysis.at_buf[10-i]);
						}
						TRACE_WP("\r\n");
						
						system_run_ram.dev_work_state.read_ahead_rollcode_sign = 0;
						g_at_analysis.at_len = 0;	
						uart_fifo_extern_clear_fifo();
						memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
						return RETURN_SUCCESS;	
					}
				}
				else
				{
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT0]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT0]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		ms_nop_delay(10); 
	}
	// ָ�ʱ
	TRACE_WP("[AT0]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_burn_rollcode_check( void )
{
	UCHAR8 ret;
	UCHAR8 dat;
	int i;
	UCHAR8 send_cmd_buf[6] = {0xAA,0x55,0x01,0x05,0x00,0x06};
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
	at_cmd_extern_tx_cmd(send_cmd_buf,6);
	us_nop_delay(1000);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==uart_fifo_extern_get_fifo_count() )	
			{
				// FIFO ��������
				break;		
			}
			// �ӽ��ջ����ȡһ���ַ�
			dat = uart_fifo_extern_get_rx_dat();
			ret = at_cmd_extern_analysis_uart_fifo_hex_cmd(dat);
			if(ret == 1)
			{
				if( (g_at_analysis.at_buf[2] == 0x01) && (g_at_analysis.at_buf[3] == 0x05 ) )
				{
					TRACE_WP("GUN MA : ");
					for(i = 0 ; i < 6 ; i++)
					{
						TRACE_WP("%02X ",g_at_analysis.at_buf[10-i]);	
					}
					TRACE_WP("\r\n");
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
					return RETURN_SUCCESS;	
				}
				else
				{
					// Э�鴦����ɺ��������������ݰ�����
					TRACE_WP("[AT3]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					at_cmd_extern_find_cmd_error();
					g_at_analysis.at_len = 0;	
					uart_fifo_extern_clear_fifo();
					return RETURN_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// Э�鴦����ɺ��������������ݰ�����
				TRACE_WP("[AT3]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				at_cmd_extern_find_cmd_error();
				g_at_analysis.at_len = 0;	
				uart_fifo_extern_clear_fifo();
				return RETURN_ERROR;
			}
		}
		// ��Чָ��ֱ�ӷ���
		ms_nop_delay(10); 
	}
	// ָ�ʱ
	TRACE_WP("[AT3]Time out AT cmd\r\n");
	at_cmd_extern_find_cmd_time_out();
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_check_sign_after_burn( void )
{
	UCHAR8 i;
	UCHAR8 dat;
	UCHAR8 ret;
	
	if( system_run_ram.dev_work_state.read_ahead_rollcode_sign == 1 )
	{
		ret = at_cmd_extern_OTPburnmode_read_ahead_rollcode();
		if( ret != RETURN_SUCCESS )
		{
			return RETURN_ERROR;
		}
		system_run_ram.dev_work_state.check_sign_after_burn = 1;
		return RETURN_SUCCESS;
	}
	
	if( system_run_ram.dev_work_state.final_burn_sign == 1 )
	{
		ret = at_cmd_extern_OTPburnmode_final_first_burn_write();
		if( ret != RETURN_SUCCESS )
		{
			return RETURN_ERROR;
		}
	}
	
	if( system_run_ram.dev_work_state.check_rollcode_work_sign == 1 )
	{
		if( system_run_ram.dev_work_state.rollcode_check_sign == 1 )
		{
			ret = at_cmd_extern_OTPburnmode_burn_rollcode_check();
			if( ret != RETURN_SUCCESS )
			{
				TRACE_WP("OTPburnmode_rollcode_check_after_burn_fail, Try Again\r\n");
				EXTERNAL_POWER_OFF;
				ms_nop_delay(50);
				EXTERNAL_POWER_ON;
				ms_nop_delay(250);
				return RETURN_ERROR;
			}
			g_at_analysis.at_len = 0;	
			uart_fifo_extern_clear_fifo();
			memset(g_at_analysis.at_buf, 0, sizeof(g_at_analysis.at_buf));
			system_run_ram.dev_work_state.check_sign_after_burn = 1;
			return RETURN_SUCCESS;
		}	
		else if( system_run_ram.dev_work_state.rollcode_check_sign == 2 )
		{
			g_at_analysis.at_len = 0;	
			uart_fifo_extern_clear_fifo();
			memset(g_at_analysis.at_buf, 0, sizeof(g_at_analysis.at_buf));
			system_run_ram.dev_work_state.check_sign_after_burn = 1;
			return RETURN_SUCCESS;
		}
		else
		{
			TRACE_WP("OTPburnmode_firmware_check_after_burn_fail, Try Again\r\n");
			g_at_analysis.at_len = 0;	
			uart_fifo_extern_clear_fifo();
			at_cmd_extern_find_cmd_error();
			EXTERNAL_POWER_OFF;
			ms_nop_delay(50);
			EXTERNAL_POWER_ON;
			ms_nop_delay(240);
			system_run_ram.dev_work_state.first_reset_sign = 0;
			system_run_ram.dev_work_state.check_rollcode_work_sign = 0;
			system_run_ram.dev_work_state.rollcode_check_sign = 0;
			return RETURN_ERROR;
		}
	}
	
	ms_nop_delay(10);
	
	if((0 != uart_fifo_extern_get_fifo_count()) && (system_run_ram.dev_work_state.first_reset_sign == 0))
	{
		for(i = 0; i < 100; i++)
		{
			dat = uart_fifo_extern_get_rx_dat();
			ret = at_cmd_extern_analysis_uart_fifo_firmware(dat);
		}
		TRACE_WP("len:%d---buf:%s---ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret);
	}
	
	return RETURN_ERROR;
}

UCHAR8 at_cmd_extern_OTPburnmode_RF_screening_before_burn( void )
{
	// ff3837e7 和  633837e6 中的 37 对应的是频点 2455MHz，如果需要更改收发频点，可以更改此参数
	//CP601接收芯片(烧录芯片)，指令:atetmf ff3837e7 6 40030104 8 5 8  400300c8 31 0 0189 400300d8 18 16  5  400300dc 4 3 0  400300cc 7 6 0                                                                                                                                                                   
	//CP601发送芯片(陪测芯片)，指令:atetmf 633837e6 3 400300a0 1  400300c8 124 400300a4 4 4 0        
	//CP601发送芯片等待返回射频测试结果 =62000001f52e4d#OK>>: 其中首字节0x62表示接收的包数为98包，测试总包数100包，>=90包表示射频测试通过；----返回结果，timeout时间控制在250ms以内
	int i,j;
	int RF_receive_char_num = 0;
	UCHAR8 dat;
	UCHAR8 ret;
	UCHAR8 RF_ret;
	UCHAR8 RF_receive_value[3];
	UCHAR8 *endptr;
	int RF_test_value;
	int times = 0;
	static bool accompanying_chip_initialization = 0;
	UCHAR8 CP601_RF_Receiver_Chip_Instruction[110] = "atetmf ff3837e7 6 40030104 8 5 8  400300c8 31 0 0189 400300d8 18 16  5  400300dc 4 3 0  400300cc 7 6 0";
	UCHAR8 CP601_RF_Sending_Chip_Instruction[110] = "atetmf 633837e6 3 400300a0 1  400300c8 124 400300a4 4 4 0";
	
	TRACE_WP("*********************************************************\r\n");
	TRACE_WP("at_cmd_extern_OTPburnmode_RF_screening_before_burn\r\n");
	
	if(accompanying_chip_initialization == 0)
	{
		RF_ret = at_cmd_extern_RF_into_OTPburnmode();
		if( RF_ret != RETURN_SUCCESS )
		{
			return RETURN_ERROR;
		}
		ms_nop_delay(50);
		at_cmd_extern_tx_string(CP601_RF_Receiver_Chip_Instruction);
		accompanying_chip_initialization = 1;
	}
	else
	{
		at_cmd_extern_tx_string(CP601_RF_Receiver_Chip_Instruction);
	}
	ms_nop_delay(20);
	at_RF_extern_tx_string(CP601_RF_Sending_Chip_Instruction);
	
	//****************************************************************************
	//接收RF参数值
	for(times = 0; times < 3; times++)
	{
		if(0 != uart_fifo_extern_get_fifo_count())
		{
			for(i = 0; i < 100; i++)
			{
				 dat = uart_fifo_extern_get_rx_dat();
				 ret = at_cmd_extern_analysis_uart_fifo_OTPburn(dat);
			}
			TRACE_WP( "len:%d**buf:%s**ret:%d \r\n", g_at_analysis.at_len,g_at_analysis.at_buf,ret );
			
			if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#OK>>:") ) )
			{
				 //取值判断
				//------------------
				for(j = 0; j < 21; j++)
				{
					if(((g_at_analysis.at_buf[j] > 0x2F) && (g_at_analysis.at_buf[j] < 0x3A)) || ((g_at_analysis.at_buf[j] > 0x60) && (g_at_analysis.at_buf[j] < 0x7B)))
					{
						TRACE_WP( "%c  ", g_at_analysis.at_buf[j] );
						RF_receive_char_num++;
					}
					else if(g_at_analysis.at_buf[j] == '=')
					{
						TRACE_WP( "RF_receive_char: " );
					}
					else
					{
						break;
					}
				}
				TRACE_WP("\r\n");
				TRACE_WP( "RF_receive_char_num: %d\r\n", RF_receive_char_num );
				
				if(RF_receive_char_num == 14)
				{
					RF_receive_value[0] = g_at_analysis.at_buf[1];
					RF_receive_value[1] = g_at_analysis.at_buf[2];
					RF_test_value = strtol(RF_receive_value, &endptr, 16);
					TRACE_WP( "RF_receive_value_str: %s---RF_test_value: 0x%x---RF_test_package: %d\r\n", RF_receive_value, RF_test_value, RF_test_value );
					
					if((RF_test_value <= 0x64) && (RF_test_value >= 0x5A))
					{
						TRACE_WP("RF_TEST_PASS !\r\n");
						system_run_ram.dev_work_state.RF_screening_sign = 1;
						uart_fifo_extern_clear_fifo();
						memset(g_at_analysis.at_buf, 0 , sizeof(g_at_analysis.at_buf));
						g_at_analysis.at_len = 0;	
						return RETURN_SUCCESS;
					}
					else
					{
						TRACE_WP("RF_test_failed !\r\n");
						at_cmd_extern_find_cmd_error();
						uart_fifo_extern_clear_fifo();
						g_at_analysis.at_len = 0;	
						return RETURN_ERROR;
					}
				}
				else if(RF_receive_char_num == 13)
				{
					RF_receive_value[0] = '0';
					RF_receive_value[1] = g_at_analysis.at_buf[1];
					RF_test_value = strtol(RF_receive_value, &endptr, 16);
					TRACE_WP( "RF_receive_value_str: %s---RF_test_value: 0x%x---RF_test_package: %d\r\n", RF_receive_value, RF_test_value, RF_test_value );
					
					TRACE_WP("RF_test_failed !\r\n");
					at_cmd_extern_find_cmd_error();
					uart_fifo_extern_clear_fifo();
					g_at_analysis.at_len = 0;	
					return RETURN_ERROR;
				}
				else
				{
					TRACE_WP("RF_receive_number_error !\r\n");
				  at_cmd_extern_find_cmd_error();
				  uart_fifo_extern_clear_fifo();
				  g_at_analysis.at_len = 0;	
				  return RETURN_ERROR;
				}
				//------------------
			}
			else if ( NULL != StrFindSubString( g_at_analysis.at_buf, (UCHAR8 *)("#ER>>:") ) )
			{
				 TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
		  	 uart_fifo_extern_clear_fifo();
			   g_at_analysis.at_len = 0;	
				 return RETURN_ERROR;
			}
			else
			{
				 // 协议处理完成后必须清零解析数据包长度
				 TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				 at_cmd_extern_find_cmd_error();
				 g_at_analysis.at_len = 0;	
				 uart_fifo_extern_clear_fifo();
				 return RETURN_ERROR;
			}
		}
		ms_nop_delay(200);
	}
	//****************************************************************************
	TRACE_WP("OTPburnmode_RF_screening_before_burn_fail, Try Again\r\n");
	g_at_analysis.at_len = 0;	
	uart_fifo_extern_clear_fifo();
	return RETURN_ERROR;
}

/************************************************************************************************
* ���������� 	
* ���������   	��
* ���������	��
* ����ֵ     �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20240819		    V1.0 			        leo		    ����
**************************************************************************************************/
void at_cmd_extern_into_factory_handle()
{
  UCHAR8 ret;
	
	//into OTP burn-mode
	if( system_run_ram.dev_work_state.in_OTPburnmode_sign == 0 )
	{
		ret = at_cmd_extern_into_OTPburnmode();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}

	if( system_run_ram.dev_work_state.RF_screening_sign == 0 )
	{
		ret = at_cmd_extern_OTPburnmode_RF_screening_before_burn();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}
	
	if(system_run_ram.dev_work_state.RF_OTPburnmode_sign == 0)
	{
		system_run_ram.dev_work_state.in_OTPburnmode_sign = 0;
		system_run_ram.dev_work_state.RF_OTPburnmode_sign = 1;
		return ;
	}
	
	if( system_run_ram.dev_work_state.get_flash_data_sign == 0 )
	{
		ret = at_cmd_extern_OTPburnmode_get_flash_data();
		return ;
	}
	
	if( system_run_ram.dev_work_state.first_burn_sign == 0 )
	{
		ret = at_cmd_extern_OTPburnmode_first_burn_write();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}
	
	if( system_run_ram.dev_work_state.second_burn_sign == 0 )
	{
		ret = at_cmd_extern_OTPburnmode_continue_first_burn_write();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}
	
	if( system_run_ram.dev_work_state.check_sign_after_burn == 0 )
	{
		ret = at_cmd_extern_OTPburnmode_check_sign_after_burn();
		if( ret != RETURN_SUCCESS )
		{
			return ;
		}
	}
	
	bouffalo_isp_extern_device_end_burn();
}

#define AT_CMD_MAIN_HANDLE


/************************************************************************************************
* ���������� 	�����յ������� �Ӵ��ڻ�����ȡһ��ָ��,�������̴���
* ���������   	
* ���������	��
* ����ֵ     �� 	
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_pkt_main_handle(void)
{
	if( system_run_ram.dev_work_state.in_factory_mode )
	{
		at_cmd_extern_into_factory_handle();
	}
}

#define START_BURN_BL
/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_start_burn(void)
{
	// �ж�flash �Ƿ��쳣
	if(system_run_ram.burn_state)
	{
		TRACE_WP("[start]Start burn ERROR flash  state=%d\r\n",system_run_ram.burn_state);
		EXTERNAL_LED_ON_H;
		EXTERNAL_LED_OK_L;
		EXTERNAL_LED_NG_H;	
		return ;
	}
	
	// ��ʼ��¼
	LED_BURN_ON;

	// ����������¼
	system_run_ram.en_burn_bl_chip = 1;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	system_run_ram.OTPmode_work_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 2;
	system_run_ram.dev_work_state.in_factory_mode = 1;
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	// �л�����
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);

	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state), 0 , sizeof(CHIP_BURN_STATE) );
	//memset( (void *)(&system_run_ram.dev_work_state), 0 , sizeof(DEV_WORK_STATE) );
}

/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_end_burn(void)
{
	// �����¼
	EXTERNAL_LED_ON_L;
	EXTERNAL_LED_OK_H;
	EXTERNAL_LED_NG_L;

	// ����������¼
	system_run_ram.en_burn_bl_chip = 0;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	system_run_ram.OTPmode_work_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 0;
	system_run_ram.chip_burn_state.eflash_curr_pack_count = 0;
	
	data_bag_num = 0;
	Initial_index = 0xc0;
	Second_Initial_address = 0x1fff8100;
	
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	system_run_ram.success_burn_num++;

	system_run_ram.chip_burn_state.end_at_cmd_time = time_system_now_time;
	TRACE_WP("######################################################################\r\n");
	TRACE_WP("[ISP]Success BURN BL Chip,All Burn Time is:%d ms , tick = %d , fail = %d\r\n",
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.success_burn_num,system_run_ram.fail_burn_num);
	TRACE_WP("Bootload \t erase flash \t Prog flash  \t Check flash \t sha256 (ms) \t   At cmd   \r\n");
	TRACE_WP(" %5d   \t   %5d     \t   %5d     \t   %5d     \t   %5d    \t   %5d   \t\r\n",
		system_run_ram.chip_burn_state.start_eflash_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.chip_burn_state.end_eflash_erase-system_run_ram.chip_burn_state.start_eflash_time,
		system_run_ram.chip_burn_state.end_eflash_prog-system_run_ram.chip_burn_state.end_eflash_erase,
		system_run_ram.chip_burn_state.end_eflash_check-system_run_ram.chip_burn_state.end_eflash_prog,
		system_run_ram.chip_burn_state.end_eflash_time-system_run_ram.chip_burn_state.end_eflash_check,
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.end_eflash_time);	
	TRACE_WP("######################################################################\r\n");

	// �л�����
	EXTERNAL_POWER_OFF;
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);

	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state), 0 , sizeof(CHIP_BURN_STATE) );
	at_cmd_extern_reset_dev_state();
	// ��λоƬ
	//EXTERNAL_POWER_SUPPLY_OFF;
	//ms_nop_delay(10);

	TRACE_WP("[end]bouffalo_isp_extern_device_end_burn\r\n");
}

/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_fail_burn( void )
{
	// ��¼ʧ��
	EXTERNAL_LED_ON_L;
	EXTERNAL_LED_OK_L;
	EXTERNAL_LED_NG_H;

	// ����������¼
	system_run_ram.en_burn_bl_chip = 0;
	// ��¼�쳣����
	system_run_ram.burn_bl_fail_tick = 0;
	system_run_ram.at_bl_chip_fail_tick = 0;
	system_run_ram.OTPmode_work_fail_tick = 0;
	// ����ģʽ�л� 1  ��¼ģʽ  2  AT ָ��ģʽ
	system_run_ram.wait_chip_work_mode = 0;
	system_run_ram.chip_burn_state.eflash_curr_pack_count = 0;
	
	data_bag_num = 0;
	Initial_index = 0xc0;
	Second_Initial_address = 0x1fff8100;
	
	// ��ʱʱ��
	system_run_ram.burn_time_out_tick = 0;

	system_run_ram.fail_burn_num++;

	system_run_ram.chip_burn_state.end_at_cmd_time = time_system_now_time;
	TRACE_WP("######################################################################\r\n");
	TRACE_WP("[ISP]Fail BURN BL Chip,All Burn Time is:%d ms , tick = %d , fail = %d\r\n",
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.success_burn_num,system_run_ram.fail_burn_num);
	TRACE_WP("Bootload \t erase flash \t Prog flash  \t Check flash \t sha256 (ms) \t   At cmd   \r\n");
	TRACE_WP(" %5d   \t   %5d     \t   %5d     \t   %5d     \t   %5d    \t   %5d   \t\r\n",
		system_run_ram.chip_burn_state.start_eflash_time-system_run_ram.chip_burn_state.start_bootload_time,
		system_run_ram.chip_burn_state.end_eflash_erase-system_run_ram.chip_burn_state.start_eflash_time,
		system_run_ram.chip_burn_state.end_eflash_prog-system_run_ram.chip_burn_state.end_eflash_erase,
		system_run_ram.chip_burn_state.end_eflash_check-system_run_ram.chip_burn_state.end_eflash_prog,
		system_run_ram.chip_burn_state.end_eflash_time-system_run_ram.chip_burn_state.end_eflash_check,
		system_run_ram.chip_burn_state.end_at_cmd_time-system_run_ram.chip_burn_state.end_eflash_time);	
	TRACE_WP("######################################################################\r\n");

	// �л�����
	EXTERNAL_POWER_OFF;
	uart_extern_burn_and_at_uart_close();
	us_nop_delay(20000);

	// ����Ĵ���
	memset( (void *)(&system_run_ram.chip_burn_state)  , 0 , sizeof(CHIP_BURN_STATE) );
	at_cmd_extern_reset_dev_state();
	// ��λоƬ
	//EXTERNAL_POWER_SUPPLY_OFF;
	
	TRACE_WP("####################\r\n"); 
	TRACE_WP(" Fail burn device \r\n");
	TRACE_WP("####################\r\n");
	ms_nop_delay(1000);
	init_extern_system_reset();	
}




