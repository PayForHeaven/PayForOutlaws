/* Verify the owning-window relationship, screen coordinates and visibility policy. */
#include <stdio.h>
#include <assert.h>
#include "../app.c"
static int minimized,ownerVisible=1,shown,hidden,posted,ownerSet,positioned;
static HWND owner=0;
static BOOL windowOK(HWND h){return h==(HWND)101||h==(HWND)202;}
static BOOL windowVisible(HWND h){assert(h==win);return ownerVisible;}
static BOOL iconic(HWND h){assert(h==win);return minimized;}
static BOOL toScreen(HWND h,POINT*p){assert(h==win&&p->x==716&&p->y==117);p->x+=50;p->y+=70;return 1;}
static BOOL position(HWND h,HWND insert,int x,int y,int w,int hgt,DWORD flags){
 assert(h==(HWND)202&&!insert&&x==766&&y==187&&w==350&&hgt==500&&flags==(0x10|0x04|0x40));positioned++;shown++;return 1;}
static BOOL show(HWND h,int n){assert(h==(HWND)202&&n==0);hidden++;return 1;}
static BOOL post(HWND h,DWORD m,WPARAM wp,LPARAM lp){assert(h==(HWND)202&&(m==0x800a||m==WM_CLOSE));posted++;return 1;}
static DWORD wait(HANDLE h,DWORD ms){assert(h==(HANDLE)77&&ms==0);return 258;}
static HWND find(HWND start,HWND after,const WCHAR*cls,const WCHAR*title){assert(!start&&eq(cls,DISCORD_CLASS)&&!title);if(!after)return (HWND)201;if(after==(HWND)201)return (HWND)202;return 0;}
static DWORD pid(HWND h,DWORD*p){*p=h==(HWND)202?300:999;return 1;}
static LONG_PTR setLong(HWND h,int idx,LONG_PTR v){assert(h==(HWND)202&&idx==-8&&v==(LONG_PTR)win);ownerSet++;owner=win;return 0;}
static HWND getParentMock(HWND h){assert(h==(HWND)202);return owner;}
static BOOL invalidate(HWND h,const RECT*r,BOOL b){return 1;}
static DWORD ticks(void){return 888;}
static BOOL closeMock(HANDLE h){return 1;}static BOOL kill(HWND h,ULONG_PTR t){return 1;}
BOOL (*IsWindow)(HWND)=windowOK;BOOL (*IsWindowVisible)(HWND)=windowVisible;BOOL (*IsIconic)(HWND)=iconic;
BOOL (*ClientToScreen)(HWND,POINT*)=toScreen;BOOL (*SetWindowPos)(HWND,HWND,int,int,int,int,DWORD)=position;
BOOL (*ShowWindow)(HWND,int)=show;BOOL (*PostMessageW)(HWND,DWORD,WPARAM,LPARAM)=post;
DWORD (*WaitForSingleObject)(HANDLE,DWORD)=wait;HWND (*FindWindowExW)(HWND,HWND,const WCHAR*,const WCHAR*)=find;
DWORD (*GetWindowThreadProcessId)(HWND,DWORD*)=pid;LONG_PTR (*SetWindowLongPtrW)(HWND,int,LONG_PTR)=setLong;HWND (*GetParent)(HWND)=getParentMock;
BOOL (*InvalidateRect)(HWND,const RECT*,BOOL)=invalidate;DWORD (*GetTickCount)(void)=ticks;BOOL (*CloseHandle)(HANDLE)=closeMock;BOOL (*KillTimer)(HWND,ULONG_PTR)=kill;
int main(void){
 win=(HWND)101;view=4;widgetProcess=(HANDLE)77;widgetPid=300;widgetPoll();
 assert(widgetWindow==(HWND)202&&ownerSet==1&&shown==1&&positioned==1&&posted==1);
 puts("PASS: attach only the expected standard-process widget as an owned top-level window");
 view=3;widgetShow();assert(hidden==1);view=4;widgetShow();assert(shown==2);
 languageOpen=1;widgetShow();assert(hidden==2);languageOpen=0;minimized=1;widgetShow();assert(hidden==3);
 minimized=0;ownerVisible=0;widgetShow();assert(hidden==4);ownerVisible=1;widgetShow();assert(shown==3);
 puts("PASS: widget follows screen coordinates and hides on tab switch, menu, minimize or hidden owner");
 return 0;
}
