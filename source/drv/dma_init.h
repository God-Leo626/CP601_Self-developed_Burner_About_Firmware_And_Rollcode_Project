/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2024-11-29 09:58:26
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-07-01 15:59:30
 * @FilePath: \project_firmware_burn - v9.0.3\source\drv\dma_init.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef  __DMA_INIT_H__
#define  __DMA_INIT_H__
#include "header.h"
//**************************************************************************************
extern DMA_InitTypeDef  DMA1_tx_Init;      // DMA 接收初始化结构体全局变量 
//**************************************************************************************


void dma1_usart1_init(u32 cmar,u16 cndtr);
void dma1_usart1_tx_data(u8 *buffer,u32 size,u16 cndtr);

void dma2_usart3_init(u32 cmar,u16 cndtr);
void dma2_usart3_tx_data(u8 *buffer,u32 size,u16 cndtr);
#endif
