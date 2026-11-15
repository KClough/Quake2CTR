/*
Test-only (build with STEREO_TEST_TOOLS=1): when sdmc:/3ds/quake2/shots/ exists, saves the
top screen every 4 seconds as shotNN.bmp (left eye, or the whole mono/wide frame) and
shotNNr.bmp (right eye, only in 3D), for checking stereo in an emulator. Called from
GLimp_EndFrame after the swap.
*/
#ifdef STEREO_TEST_TOOLS

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <3ds.h>
#include <GL/picaGL.h>

int Sys_Milliseconds (void);

static void WriteBMP (const char *path, const u8 *fb, int w)	// fb: BGR8, column-major
{
	static unsigned char row[800 * 3];
	unsigned char hdr[54];
	int x, y, rowbytes = w * 3, size = rowbytes * 240;
	FILE *f = fopen (path, "wb");

	if (!f)
		return;
	memset (hdr, 0, sizeof(hdr));
	hdr[0] = 'B'; hdr[1] = 'M';
	*(int *)(hdr + 2) = 54 + size;
	*(int *)(hdr + 10) = 54;
	*(int *)(hdr + 14) = 40;
	*(int *)(hdr + 18) = w;
	*(int *)(hdr + 22) = 240;	// bottom-up
	*(short *)(hdr + 26) = 1;
	*(short *)(hdr + 28) = 24;
	*(int *)(hdr + 34) = size;
	fwrite (hdr, 1, 54, f);

	for (y = 239; y >= 0; y--)
	{
		for (x = 0; x < w; x++)
			memcpy (row + x*3, fb + (x*240 + (239 - y))*3, 3);	// BGR8 = BMP's B,G,R
		fwrite (row, 1, rowbytes, f);
	}
	fclose (f);
}

void Test_DumpTop (void)
{
	static int	checked, enabled, count, next;
	struct stat	st;
	char		path[64];
	u16		fw, fh;
	u8		*fb;
	int		now = Sys_Milliseconds ();

	if (!checked)
	{
		checked = 1;
		enabled = stat ("sdmc:/3ds/quake2/shots", &st) == 0;
		next = now + 8000;
	}
	if (!enabled || now < next || count >= 100)
		return;
	next = now + 4000;

	// wait for this frame's transfers and swap; the back buffer then holds the
	// previous frame, both eyes complete
	glFinish ();
	gspWaitForVBlank ();

	fb = gfxGetFramebuffer (GFX_TOP, GFX_LEFT, &fw, &fh);
	GSPGPU_InvalidateDataCache (fb, fw * fh * 3);
	snprintf (path, sizeof(path), "sdmc:/3ds/quake2/shots/shot%02d.bmp", count);
	WriteBMP (path, fb, fh);

	if (gfxIs3D ())
	{
		fb = gfxGetFramebuffer (GFX_TOP, GFX_RIGHT, &fw, &fh);
		GSPGPU_InvalidateDataCache (fb, fw * fh * 3);
		snprintf (path, sizeof(path), "sdmc:/3ds/quake2/shots/shot%02dr.bmp", count);
		WriteBMP (path, fb, fh);
	}
	count++;
}

#endif
