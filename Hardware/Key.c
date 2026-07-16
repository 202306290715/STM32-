#include "key.h"  // 包含自定义的头文件以便使用按键相关的定义

// 定义按键状态和计数变量
u8 key1_long_flag, key2_long_flag, key3_long_flag, key4_long_flag; // 按键长按标志位
u8 key1_lock_flag, key2_lock_flag, key3_lock_flag, key4_lock_flag; // 按键自锁标志位
u16 key1_cnt, key2_cnt, key3_cnt, key4_cnt;                       // 按键检测计数器
u16 key1_cnt2, key2_cnt2, key3_cnt2, key4_cnt2;                   // 用于处理连击的计数器
u8 KeyNum = 0;  // 当前触发的按键编号

/**
  * @brief  按键初始化
  * @param  无
  * @retval 无
  */
void Key_Init(void)
{
    // 打开GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure; // 定义GPIO初始化结构体
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // 设置为上拉输入模式
    GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN | KEY2_GPIO_PIN | KEY3_GPIO_PIN | KEY4_GPIO_PIN; // 初始化的按键引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 设置GPIO的速度
    GPIO_Init(KEY_PROT, &GPIO_InitStructure); // 应用初始化设置
}

/**
  * @brief  按键扫描函数，获取按键状态
  * @param  无
  * @retval 返回触发按键的键值
  */
void Key_scan(void)
{
    // 处理KEY1的按键逻辑
    if(KEY1) // 判断KEY1是否未按下
    {
        key1_lock_flag = 0; // 清零自锁标志
        key1_cnt = 0; // 清零计数器
        if(key1_long_flag) // 检查是否为长按
        {
            key1_long_flag = 0; // 清零长按标志位
            KeyNum = 11; // 赋值为长按键值编码
        }
    }
    else if(!key1_lock_flag) // 如果KEY1被按下且未自锁
    {
        key1_cnt++; // 增加按键消抖计数
        if(key1_cnt > KEY_DELAY_TIME) // 检查是否超过消抖时间
        {
            key1_cnt = 0; // 复位计数器
            KeyNum = 1; // 赋值为短按键值编码
            key1_lock_flag = 1; // 设置自锁标志，避免重复触发
        }
    }
    else if(key1_cnt < KEY_Continue_TIME) // 如果计数小于连击触发时间
    {
        key1_cnt++; // 增加连击计数
    }
    else // 如果计数大于等于连击触发时间
    {
        key1_cnt++; // 增加长按计数
        key1_cnt2++; // 增加连击延时计数
        if(key1_cnt2 > KEY_Continue_Trigger_TIME) // 检查连击延时
        {
            key1_cnt2 = 0; // 清零连击延时计数
            KeyNum = 1; // 赋值为连击编码键值
        }
        if(key1_cnt > KEY_LONG_TIME) // 检查是否达到长按时间
        {
            key1_long_flag = 1; // 设置长按标志位
        }
    }

    // 处理KEY2的按键逻辑
    if(KEY2) // 如果KEY2未按下
    {
        key2_lock_flag = 0; // 清零自锁标志
        key2_cnt = 0; // 清零计数器
        if(key2_long_flag) // 检查是否为长按
        {
            key2_long_flag = 0; // 清零长按标志位
            KeyNum = 22; // 赋值为长按键值编码
        }
    }
    else if(!key2_lock_flag) // 如果KEY2被按下且未自锁
    {
        key2_cnt++; // 增加按键消抖计数
        if(key2_cnt > KEY_DELAY_TIME) // 检查消抖时间
        {
            key2_cnt = 0; // 复位计数器
            KeyNum = 2; // 赋值为短按键值编码
            key2_lock_flag = 1; // 设置自锁标志，避免重复触发
        }
    }
    else if(key2_cnt < KEY_Continue_TIME) // 如果计数小于连击触发时间
    {
        key2_cnt++; // 增加连击计数
    }
    else // 如果计数大于等于连击触发时间
    {
        key2_cnt++; // 增加长按计数
        key2_cnt2++; // 增加连击延时计数
        if(key2_cnt2 > KEY_Continue_Trigger_TIME) // 检查连击延时
        {
            key2_cnt2 = 0; // 清零连击延时计数
            KeyNum = 2; // 赋值为连击编码键值
        }
        if(key2_cnt > KEY_LONG_TIME) // 检查是否达到长按时间
        {
            key2_long_flag = 1; // 设置长按标志位
        }
    }

    // 处理KEY3的按键逻辑
    if(KEY3) // 如果KEY3未按下
    {
        key3_lock_flag = 0; // 清零自锁标志
        key3_cnt = 0; // 清零计数器
        if(key3_long_flag) // 检查是否为长按
        {
            key3_long_flag = 0; // 清零长按标志位
            KeyNum = 33; // 赋值为长按键值编码
        }
    }
    else if(!key3_lock_flag) // 如果KEY3被按下且未自锁
    {
        key3_cnt++; // 增加按键消抖计数
        if(key3_cnt > KEY_DELAY_TIME) // 检查消抖时间
        {
            key3_cnt = 0; // 复位计数器
            KeyNum = 3; // 赋值为短按键值编码
            key3_lock_flag = 1; // 设置自锁标志，避免重复触发
        }
    }
    else if(key3_cnt < KEY_Continue_TIME) // 如果计数小于连击触发时间
    {
        key3_cnt++; // 增加连击计数
    }
    else // 如果计数大于等于连击触发时间
    {
        key3_cnt++; // 增加长按计数
        key3_cnt2++; // 增加连击延时计数
        if(key3_cnt2 > KEY_Continue_Trigger_TIME) // 检查连击延时
        {
            key3_cnt2 = 0; // 清零连击延时计数
            KeyNum = 3; // 赋值为连击编码键值
        }
        if(key3_cnt > KEY_LONG_TIME) // 检查是否达到长按时间
        {
            key3_long_flag = 1; // 设置长按标志位
        }
    }

    // 处理KEY4的按键逻辑
    if(KEY4) // 如果KEY4未按下
    {
        key4_lock_flag = 0; // 清零自锁标志
        key4_cnt = 0; // 清零计数器
        if(key4_long_flag) // 检查是否为长按
        {
            key4_long_flag = 0; // 清零长按标志位
            KeyNum = 44; // 赋值为长按键值编码
        }
    }
    else if(!key4_lock_flag) // 如果KEY4被按下且未自锁
    {
        key4_cnt++; // 增加按键消抖计数
        if(key4_cnt > KEY_DELAY_TIME) // 检查消抖时间
        {
            key4_cnt = 0; // 复位计数器
            KeyNum = 4; // 赋值为短按键值编码
            key4_lock_flag = 1; // 设置自锁标志，避免重复触发
        }
    }
    else if(key4_cnt < KEY_Continue_TIME) // 如果计数小于连击触发时间
    {
        key4_cnt++; // 增加连击计数
    }
    else // 如果计数大于等于连击触发时间
    {
        key4_cnt++; // 增加长按计数
        key4_cnt2++; // 增加连击延时计数
        if(key4_cnt2 > KEY_Continue_Trigger_TIME) // 检查连击延时
        {
            key4_cnt2 = 0; // 清零连击延时计数
            KeyNum = 4; // 赋值为连击编码键值
        }
        if(key4_cnt > KEY_LONG_TIME) // 检查是否达到长按时间
        {
            key4_long_flag = 1; // 设置长按标志位
        }
    }
}
