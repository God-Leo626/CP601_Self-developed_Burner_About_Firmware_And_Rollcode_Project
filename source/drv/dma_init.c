#include "stm32f10x.h"
#include "dma_init.h"
#include "Header.h"
DMA_InitTypeDef  DMA1_tx_Init;      // DMA 接收初始化结构体全局变量

void dma1_usart1_init(u32 cmar,u16 cndtr)
{
	NVIC_InitTypeDef  NVIC_InitStructure ;
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);						//使能DMA1时钟

	//*****DMA_USART1_RX  USART1->RAM的数据传输******
//	DMA_DeInit(DMA1_Channel5);												//将DMA的通道3寄存器重设为缺省值 
//	DMA1_rx_Init.DMA_PeripheralBaseAddr = (u32)&(USART1->DR);					//启动传输前装入实际RAM地址
//	DMA1_rx_Init.DMA_MemoryBaseAddr = (u32)USART1_RX_BUF_1;            		//设置接收缓冲区首地址
//	DMA1_rx_Init.DMA_DIR = DMA_DIR_PeripheralSRC;								//数据传输方向，从外设读取到内存
//	DMA1_rx_Init.DMA_BufferSize = USART1_REC_LEN;							    //DMA通道的DMA缓存的大小
//	DMA1_rx_Init.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设地址寄存器不变
//	DMA1_rx_Init.DMA_MemoryInc = DMA_MemoryInc_Enable;							//内存地址寄存器递增
//	DMA1_rx_Init.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;			//数据宽度为8位
//	DMA1_rx_Init.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//数据宽度为8位
//	DMA1_rx_Init.DMA_Mode = DMA_Mode_Normal;									//工作在正常模式
//	DMA1_rx_Init.DMA_Priority = DMA_Priority_VeryHigh; 							//DMA通道 x拥有高优先级 
//	DMA1_rx_Init.DMA_M2M = DMA_M2M_Disable;									//DMA通道x没有设置为内存到内存传输 
//	DMA_Init(DMA1_Channel5,&DMA1_rx_Init); 									//对DMA通道5进行初始化
	
	
	//******DMA_USART1_TX  RAM->USART1的数据传输*******
	DMA_DeInit(DMA1_Channel4);												//将DMA的通道2寄存器重设为缺省值 
	DMA1_tx_Init.DMA_PeripheralBaseAddr = (u32)&(USART1->DR);					//启动传输前装入实际RAM地址
	DMA1_tx_Init.DMA_MemoryBaseAddr = cmar;              		//设置发送缓冲区首地址
	DMA1_tx_Init.DMA_DIR = DMA_DIR_PeripheralDST; 								//数据传输方向，从内存发送到外设
	DMA1_tx_Init.DMA_BufferSize = cndtr;							    //DMA通道的DMA缓存的大小
	DMA1_tx_Init.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设地址寄存器不变
	DMA1_tx_Init.DMA_MemoryInc = DMA_MemoryInc_Enable;							//内存地址寄存器递增
	DMA1_tx_Init.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;			//数据宽度为8位
	DMA1_tx_Init.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//数据宽度为8位
	DMA1_tx_Init.DMA_Mode = DMA_Mode_Normal;									//工作在正常模式
	DMA1_tx_Init.DMA_Priority = DMA_Priority_High; 							//DMA通道 x拥有高优先级 
	DMA1_tx_Init.DMA_M2M = DMA_M2M_Disable;									//DMA通道x没有设置为内存到内存传输
	DMA_Init(DMA1_Channel4,&DMA1_tx_Init); 									//对DMA通道4进行初始化
	
//	//DMA1通道3 NVIC 配置
//	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel5_IRQn;				//NVIC通道设置
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 9 ;				//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;						//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;							//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);											//根据指定的参数初始化NVIC寄存器
// 
//	//DMA1通道2 NVIC 配置
//	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel4_IRQn;				//NVIC通道设置
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 9 ;				//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;						//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;							//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);											//根据指定的参数初始化NVIC寄存器

//	DMA_ITConfig(DMA1_Channel5,DMA_IT_TC,ENABLE);							//开USART1 Rx DMA中断
//	DMA_ITConfig(DMA1_Channel4,DMA_IT_TC,ENABLE);							//开USART1 Tx DMA中断
	 
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);        					//开启串口DMA发送
//	USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);        					//开启串口DMA接收
	
//	DMA_Cmd(DMA1_Channel5,DISABLE);           								//使DMA通道5停止工作 rx
	DMA_Cmd(DMA1_Channel4,DISABLE);           								//使DMA通道4停止工作 tx
}

void dma1_usart1_tx_data(u8 *buffer,u32 size,u16 cndtr)  
{
	if(	size < cndtr )
	{
		DMA_Cmd (DMA1_Channel4,DISABLE);							 // DMA失能, 确保后面的dma相关设置有效
		DMA1_tx_Init.DMA_PeripheralBaseAddr = (u32)&USART1->DR;      // 配置DMA发送时接收源地址
		DMA1_tx_Init.DMA_MemoryBaseAddr = (u32)buffer;               // DMA发送时发射端数组地址

		DMA1_tx_Init.DMA_BufferSize = size;                          // 发送数据量
		DMA_Init(DMA1_Channel4, &DMA1_tx_Init);                      // 初始化 usart1 的 tx dma通道
		//****************************************
		DMA_Cmd (DMA1_Channel4,ENABLE);							     // DMA使能,开始发送	
		while(DMA_GetFlagStatus(DMA1_FLAG_TC4) == RESET) ;           // 等待发送完成
		
		DMA_ClearFlag(DMA1_FLAG_TC4);                                // 清除完成标志
		DMA_Cmd (DMA1_Channel4,DISABLE);							 // DMA失能
	
	}
   

}
//--------------------------------------------------------------------------------------------------------------//
void dma2_usart3_init(u32 cmar,u16 cndtr)
{
	NVIC_InitTypeDef  NVIC_InitStructure ;
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);						//使能DMA1时钟

	//*****DMA_USART1_RX  USART1->RAM的数据传输******
//	DMA_DeInit(DMA1_Channel5);												//将DMA的通道3寄存器重设为缺省值 
//	DMA1_rx_Init.DMA_PeripheralBaseAddr = (u32)&(USART1->DR);					//启动传输前装入实际RAM地址
//	DMA1_rx_Init.DMA_MemoryBaseAddr = (u32)USART1_RX_BUF_1;            		//设置接收缓冲区首地址
//	DMA1_rx_Init.DMA_DIR = DMA_DIR_PeripheralSRC;								//数据传输方向，从外设读取到内存
//	DMA1_rx_Init.DMA_BufferSize = USART1_REC_LEN;							    //DMA通道的DMA缓存的大小
//	DMA1_rx_Init.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设地址寄存器不变
//	DMA1_rx_Init.DMA_MemoryInc = DMA_MemoryInc_Enable;							//内存地址寄存器递增
//	DMA1_rx_Init.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;			//数据宽度为8位
//	DMA1_rx_Init.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//数据宽度为8位
//	DMA1_rx_Init.DMA_Mode = DMA_Mode_Normal;									//工作在正常模式
//	DMA1_rx_Init.DMA_Priority = DMA_Priority_VeryHigh; 							//DMA通道 x拥有高优先级 
//	DMA1_rx_Init.DMA_M2M = DMA_M2M_Disable;									//DMA通道x没有设置为内存到内存传输 
//	DMA_Init(DMA1_Channel5,&DMA1_rx_Init); 									//对DMA通道5进行初始化
	
	
	//******DMA_USART3_TX  RAM->USART3的数据传输*******
	DMA_DeInit(DMA1_Channel2);												//将DMA的通道2寄存器重设为缺省值 
	DMA1_tx_Init.DMA_PeripheralBaseAddr = (u32)&(USART3->DR);					//启动传输前装入实际RAM地址
	DMA1_tx_Init.DMA_MemoryBaseAddr = cmar;              		//设置发送缓冲区首地址
	DMA1_tx_Init.DMA_DIR = DMA_DIR_PeripheralDST; 								//数据传输方向，从内存发送到外设
	DMA1_tx_Init.DMA_BufferSize = cndtr;							    //DMA通道的DMA缓存的大小
	DMA1_tx_Init.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设地址寄存器不变
	DMA1_tx_Init.DMA_MemoryInc = DMA_MemoryInc_Enable;							//内存地址寄存器递增
	DMA1_tx_Init.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;			//数据宽度为8位
	DMA1_tx_Init.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//数据宽度为8位
	DMA1_tx_Init.DMA_Mode = DMA_Mode_Normal;									//工作在正常模式
	DMA1_tx_Init.DMA_Priority = DMA_Priority_High; 							//DMA通道 x拥有高优先级 
	DMA1_tx_Init.DMA_M2M = DMA_M2M_Disable;									//DMA通道x没有设置为内存到内存传输
	DMA_Init(DMA1_Channel2,&DMA1_tx_Init); 									//对DMA通道4进行初始化
	
//	//DMA1通道3 NVIC 配置
//	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel5_IRQn;				//NVIC通道设置
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 9 ;				//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;						//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;							//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);											//根据指定的参数初始化NVIC寄存器
// 
//	//DMA1通道2 NVIC 配置
//	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel4_IRQn;				//NVIC通道设置
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 9 ;				//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;						//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;							//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);											//根据指定的参数初始化NVIC寄存器

//	DMA_ITConfig(DMA1_Channel5,DMA_IT_TC,ENABLE);							//开USART1 Rx DMA中断
//	DMA_ITConfig(DMA1_Channel4,DMA_IT_TC,ENABLE);							//开USART1 Tx DMA中断
	 
	USART_DMACmd(USART3, USART_DMAReq_Tx, ENABLE);        					//开启串口DMA发送
//	USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);        					//开启串口DMA接收
	
//	DMA_Cmd(DMA1_Channel5,DISABLE);           								//使DMA通道5停止工作 rx
	DMA_Cmd(DMA1_Channel2,DISABLE);           								//使DMA通道4停止工作 tx
}

void dma2_usart3_tx_data(u8 *buffer,u32 size,u16 cndtr)  
{
	if(	size < cndtr )
	{
		DMA_Cmd (DMA1_Channel2,DISABLE);							 // DMA失能, 确保后面的dma相关设置有效
		DMA1_tx_Init.DMA_PeripheralBaseAddr = (u32)&USART3->DR;      // 配置DMA发送时接收源地址
		DMA1_tx_Init.DMA_MemoryBaseAddr = (u32)buffer;               // DMA发送时发射端数组地址

		DMA1_tx_Init.DMA_BufferSize = size;                          // 发送数据量
		DMA_Init(DMA1_Channel2, &DMA1_tx_Init);                      // 初始化 usart1 的 tx dma通道
		//****************************************
		DMA_Cmd (DMA1_Channel2,ENABLE);							     // DMA使能,开始发送	
		
		while(DMA_GetFlagStatus(DMA1_FLAG_TC2) == RESET) ;           // 等待发送完成
		
		DMA_ClearFlag(DMA1_FLAG_TC2);                                // 清除完成标志
		DMA_Cmd (DMA1_Channel2,DISABLE);							 // DMA失能
	
	}
   

}



