#include "pc_timer.h"


////计时开始
//void pc_timer_start(PC_TimerM_h_Handle* Handle)
//{
//    Handle->e_dw_TimingCount = Handle->e_dw_Timing;
//    Handle->e_u_State = 1;
//}


////计时停止
//void pc_timer_stop(PC_TimerM_h_Handle* Handle)
//{
//    Handle->e_dw_TimingCount = 0;
//    Handle->e_u_State = 0;
//}



////计时处理，放到定时器中断回调函数里面
//void pc_timer_Deal(PC_TimerM_h_Handle* Handle)
//{
//    if(Handle->e_u_State == 1)//状态为1
//    {
//        if(Handle->e_dw_TimingCount > 0)//计数大于0
//        {
//            Handle->e_dw_TimingCount--;//计数累减
//        }
//        else//计数等于0
//        {
//						Handle->e_u_State = 0;//状态重置
//            Handle->func();//执行函数
//            
//        }
//    }
//}







