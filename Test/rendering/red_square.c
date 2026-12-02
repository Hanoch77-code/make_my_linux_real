#include <fcntl.h>
#include <linux/fb.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <math.h>
struct fb_var_screeninfo v;
struct fb_fix_screeninfo f;
size_t size;
uint8_t *fb;
int bpp ;
void line(int,int,int,int);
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
	printf("%d\n",bpp);
	for(int y = 100; y <= 200;y++)
	{
		for(int x = 100;x <= 200;x++)
		{
			uint32_t *p = (uint32_t *)(fb + y*f.line_length + x * bpp);
			*p = 0x00FF0000;
		}
	}
	
//Formula to verify if a point in the circle is know the circle euquation given by
// (x-h)^2 + (y-k)^2 = r^2 is (h,k) is the centre point of circle and r is the radius
// But the pixel are not perfectly in circle but in rectangle so the output shows only few pixel so we need to add tolerance
// So we add tolerance and so thickness.
int thick = 1;
int h = 450,k = 450,r = 50;
	for(int y = k - r;y <= k + r;y++)
	{
		for(int x = h - r; x <= h + r;x++)
		{
			int d2 = pow(x-h,2) + pow(y-k,2);
			if(d2 >= r*(r-thick) && d2 <= r*(r+thick))
			{
				uint32_t *p = (uint32_t*)(fb + y*f.line_length + x*bpp);
				*p = 0x0000FF00;
			}
		}
	}
	
	for(int y = 0;y<=100;y++)
	{
		for(int x = 0;x<=100;x++)
		{
			if(pow(x-50,2) + pow(y - 50,2) >=2500){
				uint32_t *p = (uint32_t*)(fb + y*f.line_length + x*bpp);
				*p = 0x0000FF00;
			}
		}
	}

// Sine function (sinx,t)

int y = 500;
float offset =0;
int prevo = 0,prevx = 0;	
		for(int x = 0;x<=50;x++)
		{
			offset = sin(x*0.1)*50;
//			printf("o:%d\n",o);
			int o = y+(int)offset;
			uint32_t *p = (uint32_t*)(fb + o*f.line_length + x*bpp);
			*p = 0x000000FF;
			line(prevx,prevo,x,o);
			prevo = o;
			prevx = x;
		}
int y1 = 100,x1 = 100;
int y2 = 500,x2 = 400;

line(100,100,500,510);
	
	sleep(3);
	munmap(fb,size);
	close(fd);
	return 0;
}



void line(int x1,int y1,int x2,int y2)
{
	int dx = x2-x1;
	int dy = y2-y1;
	if(dx != 0){
	for(int x = x1;x<=x2;x++)
	{
		int y = (int)(((float)dy / dx) * (x - x1)) + y1;
		uint32_t *p = (uint32_t*)(fb + y*f.line_length+x*bpp);
		*p = 0x00FF00FF;
	}
}
}
