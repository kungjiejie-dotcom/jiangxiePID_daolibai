#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include <math.h>

#define EPSILON		0.001

void PID_Updata(PID_t *p)
{
	p->Error1=p->Error0;
	p->Error0=p->Target-p->Actual;
	
	if (p->Ki != 0)					//如果Ki不为0
	{
		p->ErrorInt += p->Error0;	//进行误差积分
	}
	else							//否则
	{
		p->ErrorInt = 0;			//误差积分直接归0
	}

	p->Out=p->Kp*p->Error0
				+p->Ki*p->ErrorInt
				+p->Kd*(p->Error0-p->Error1);
	if(p->Out>p->OutMax){p->Out=p->OutMax;}
	if(p->Out<p->OutMin){p->Out=p->OutMin;}
	
	
}

