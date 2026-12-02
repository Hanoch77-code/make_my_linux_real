#include <fcntl.h>
#include <linux/fb.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main(){
	int fb = open("/dev/fb0",O_RDWR);
	if(fb < 0){ perror("open /dev/fb0"); return 1;}

	struct fb_fix_screeninfo f;
	struct fb_var_screeninfo v;
	ioctl(fb, FBIOGET_FSCREENINFO,&f);
	ioctl(fb, FBIOGET_VSCREENINFO,&v);

	printf("Driver ID   : %s\n",f.id);
	printf("Resolution  : %ux%u\n",v.xres,v.yres);
	printf("Virtual     : %ux%u\n",v.xres_virtual,v.yres_virtual);
	printf("Bits/Pixel  : %u\n",v.bits_per_pixel);
	printf("Line length : %u bytes\n",f.line_length);
	printf("Video memory: %u bytes\n",f.smem_len);

	close(fb);
	return 0;

}
