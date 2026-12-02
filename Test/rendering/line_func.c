#include <fcntl.h>
#include <linux/fb.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>

struct fb_var_screeninfo v;
struct fb_fix_screeninfo f;
size_t size;
uint8_t *fb;
int bpp;
uint32_t *p;
int plot(int x,int y,uint32_t color)
{   
   if(x < 0 || y < 0 || x >= (int)v.xres || y >= (int)v.yres) return -1; 
   p = (uint32_t *)(fb + y*f.line_length + x * bpp);
    *p = color;
}


void linelow(int x0,int y0,int x1,int y1)
{
    int dy = y1-y0;
    int dx = x1-x0;
    int D = 2*dy - dx;
    int y = y0;
    int yi = 1;
    if(dy < 0)
    {
        yi = -1;
        dy = -dy;
    }
    for (int x = x0; x <= x1; x++)
    {
        /* code */
        plot(x,y,0x00FF0000);
        if(D > 0)
        {
            y = y + yi;
            D = D + (2*(dy-dx));
        }
        else
        {
            D = D + 2*dy;
        }
    }
    
    return;
}
void linehigh(int x0,int y0,int x1,int y1)
{
    int dy = y1-y0;
    int dx = x1-x0;
    int D = 2*dy - dx;
    int x = x0;
    int xi = 1;
    if(dx < 0)
    {
        xi = -1;
        dx = -dx;
    }
    for (int y = y0; y <= y1; y++)
    {
        /* code */
        plot(x,y,0x00FF0000);
        if(D > 0)
        {
            x = x + xi;
            D = D + (2*(dx-dy));
        }
        else
        {
            D = D + 2*dx;
        }
    }
    
    return;
}
void line(int x0,int y0,int x1,int y1)
{
    if(abs(y1 - y0) < abs(x1-x0))
    {
        if(x0 > x1){
        linelow(x1,y1,x0,y0);
        }
        else{
        linelow(x0,y0,x1,y1);
        }
    }
    else
    {
        if(y0>y1)
        {
            linehigh(x1,y1,x0,y0);
        }
        else{
            linehigh(x0,y0,x1,y1);
        }
    }
    return;
}

void sinewave()
{
    int y = 500;
    float offset =0;
    int prevo = y,prevx = 0;	
    double total_cycles = 3.0;
		for(int x = 0;x<v.xres;x++)
		{
            double progress = (double)x/(double)v.xres;
            double angle = 2.0 * M_PI*total_cycles*progress;
			offset = sin(angle)*50;
//			printf("o:%d\n",o);
			int o = y+(int)offset;
            if(x > 0){
			line(prevx,prevo,x,o);
            }
			prevo = o;
			prevx = x;
		}
}

int main()
{
int fd = open("/dev/fb0",O_RDWR);
	if(fd < 0){ perror("open /dev/fb0"); return 1;}

	
	ioctl(fd, FBIOGET_VSCREENINFO,&v);
	ioctl(fd,FBIOGET_FSCREENINFO,&f);

	size = f.line_length * v.yres;
	 fb = mmap(NULL,size,PROT_READ | PROT_WRITE, MAP_SHARED,fd, 0);
	if(fb == MAP_FAILED){ perror("mmap"); return 1;}

	bpp = v.bits_per_pixel/8;

	for(int y = 100; y <= 200;y++)
	{
		for(int x = 100;x <= 200;x++)
		{
			p = (uint32_t *)(fb + y*f.line_length + x * bpp);
			*p = 0x00FF0000;
		}
	}

    line(100,10,20,30);
    sinewave();
    sleep(3);
    return 0;
}