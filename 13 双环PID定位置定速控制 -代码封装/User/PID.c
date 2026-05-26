#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include <math.h>

#define EPSILON		0.001

void PID_Updata(PID_t *p)
{
	p->Error1=p->Error0;
	p->Error0=p->Target-p->Actual;
	
	if(fabs(p->Ki)>EPSILON)
	{p->ErrorInt+=p->Error0;}
	else
	{p->ErrorInt=0;}
	
	p->Out=p->Kp*p->Error0
				+p->Ki*p->ErrorInt
				+p->Kp*(p->Error0-p->Error1);
	if(p->Out>p->OutMax){p->Out=p->OutMax;}
	if(p->Out<p->OutMin){p->Out=p->OutMin;}
	
	
}

