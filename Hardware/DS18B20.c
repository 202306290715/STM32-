#include "ds18b20.h"  

u16 DS18B20_750ms_Flag = 0;  // 标志变量，用于指示750ms计时
u16 ds18b20_time = 0;         // 计时变量，用于跟踪时间

// 初始化DS18B20传感器
void DS18B20_Init(void)
{
    // 开启GPIOA的时钟，使能GPIOA外设
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;  // 定义GPIO初始化结构体
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // 设置为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = DS18B20;          // 选择GPIO_Pin_4
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 设置IO口速度为50MHz
    GPIO_Init(DS18B20_PROT, &GPIO_InitStructure);   // 初始化GPIO
    DS18B20_High;  // 将GPIO_Pin_4设置为高电位
}

// 根据命令设置GPIO_Pin_4为输出或输入
void DS18B20_Write_Out_Input(u8 cmd)
{
    GPIO_InitTypeDef GPIO_InitStructure;  // 定义GPIO初始化结构体
    
    if(cmd)  // 如果cmd为1，设置为输出；如果为0，设置为输入
    {
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // 设置为推挽输出模式
        GPIO_InitStructure.GPIO_Pin = DS18B20;          // 选择GPIO_Pin_4
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 设置IO口速度为50MHz
        GPIO_Init(DS18B20_PROT, &GPIO_InitStructure);   // 初始化GPIO
    }
    else
    {
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 设置为上拉输入模式
        GPIO_InitStructure.GPIO_Pin = DS18B20;          // 选择GPIO_Pin_4
        GPIO_Init(DS18B20_PROT, &GPIO_InitStructure);   // 初始化GPIO
    }
}

// 发送复位信号，并读取设备是否应答
u8 DS18B20_Write_Reset(void)
{
    u8 dat;  // 存储设备应答状态
    
    DS18B20_Write_Out_Input(1); // 设置引脚为输出
    DS18B20_Low;                 // 将GPIO_Pin_4拉低
    Delay_us(480);               // 延迟480us，保持低电位以复位设备
    DS18B20_High;                // 将GPIO_Pin_4置为高电位
    Delay_us(60);                // 延迟60us，以等待应答
    DS18B20_Write_Out_Input(0); // 设置引脚为输入，读取输入状态
    dat = GPIO_ReadInputDataBit(DS18B20_PROT,DS18B20); // 读取应答，0为应答，1为不应答
    Delay_us(420);               // 延迟420us，等待设备稳定

    return dat;  // 返回应答状态
}

// 向DS18B20发送一个字节数据
void DS18B20_Write_Byte(u8 cmd)
{
    for(u8 i = 0; i < 8; i++)  // 循环8次，逐位发送字节
    {
        DS18B20_Write_Out_Input(1); // 设置引脚GPIO_Pin_4为输出
        DS18B20_Low;                 // 将引脚拉低
        Delay_us(2);                 // 延迟2us
        
        // 根据命令的最低位决定引脚状态
        if(cmd & 0x01) DS18B20_High; // 如果当前位为1，拉高GPIO_Pin_4
        else DS18B20_Low;             // 否则保持GPIO_Pin_4为低电位
        
        Delay_us(60);            // 延迟60us，确保数据稳定
        DS18B20_High;           // 结束位设置为高电位
        
        cmd >>= 1;             // 右移命令，准备发送下一位
    }
}

// 从DS18B20读取一个字节数据
u8 DS18B20_Read_Byte(void)
{
    u8 dat = 0;  // 初始化返回的数据为0
    
    for(u8 i = 0; i < 8; i++)  // 循环8次，读取字节
    {
        dat >>= 1;          // 右移数据，准备存放新读取的位
        
        DS18B20_Write_Out_Input(1); // 设置GPIO_Pin_4为输出
        DS18B20_Low;                 // 将GPIO_Pin_4拉低
        Delay_us(2);                 // 延迟2us
        DS18B20_High;                // 将GPIO_Pin_4为高电位
        DS18B20_Write_Out_Input(0); // 设置GPIO_Pin_4为输入
        
        // 读取引脚状态并存放到dat的最高位
        if(GPIO_ReadInputDataBit(DS18B20_PROT,DS18B20) == SET)
        {
            dat |= 0x80;  // 如果为高电平，设置dat的最高位置1
        }
        
        Delay_us(60); // 延迟60us，等待稳定
    }
    return dat; // 返回读取的字节
}

// 读取温度值，并存储到传入的指针中
void DS18B20_Read_Temp(float *temp)
{
    u8 MSB = 0, MSL = 0; // 定义高字节和低字节
    u16 Temp = 0;        // 定义温度总值
    
    // 发送复位信号并检测应答
    if(DS18B20_Write_Reset() == RESET)
    {
        // 重新发送复位
        DS18B20_Write_Reset();
        DS18B20_Write_Byte(0XCC); // 发送跳过ROM命令
        DS18B20_Write_Byte(0X44); // 发送开始温度转换命令
        
        DS18B20_750ms_Flag = 1; // 设置750ms标志，期间等待转换完成
        if(ds18b20_time > 750) // 如果已等待超过750ms
        {
            DS18B20_750ms_Flag = 0; // 重置标志
            ds18b20_time = 0;       // 重置计时
            
            DS18B20_Write_Reset();  // 发送复位信号
            DS18B20_Write_Byte(0XCC); // 发送跳过ROM命令
            DS18B20_Write_Byte(0XBE); // 发送读取温度命令
            
            MSL = DS18B20_Read_Byte(); // 读取低字节
            MSB = DS18B20_Read_Byte(); // 读取高字节
            Temp = MSB;                // 获取高字节
            Temp = (Temp << 8 )| MSL;    // 合并高字节和低字节
            
            // 检查温度数据的符号位
            if((Temp & 0XF800) == 0XF800)  // 如果标志位为负
            { 
                *temp = (((~Temp) + 0X01) * -0.0625); // 计算负温度
            }
            else
            {
                *temp = Temp * 0.0625; // 计算正温度DS18B20的分辨率通常为0.0625°C，因此要将读取的原始值转换为实际的温度值，需要乘以0.0625。
            }       
        }
    }
}
